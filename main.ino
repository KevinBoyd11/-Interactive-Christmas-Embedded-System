#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <AccelStepper.h>

// =================================
// LCD
// =================================

LiquidCrystal_I2C lcd(0x27, 16, 2);

// PIN ASSIGNMENTS

// LEDs: Green, Red, Green, Red
const int leds[] = {4, 23, 32, 33};

// Song buttons
const int button1 = 25;
const int button2 = 26;

// Passive buzzer
const int buzzer = 27;

// Joystick
const int joystickX = 34;
const int joystickSW = 5;

// ULN2003 stepper driver
const int motorIN1 = 13;
const int motorIN2 = 14;
const int motorIN3 = 18;
const int motorIN4 = 19;

// =================================
// STEPPER MOTOR
// =================================

AccelStepper stepper(
  AccelStepper::HALF4WIRE,
  motorIN1, motorIN3, motorIN2, motorIN4
);

const float SLOW_SPEED = 175.0;

bool motorRunning = false;
bool lastJoystickButton = HIGH;
unsigned long lastJoystickPress = 0;

// =================================
// PWM SETTINGS
// =================================

const int LED_BRIGHTNESS = 200;

// =================================
// BUTTON INTERRUPTS
// =================================

volatile bool button1Flag = false;
volatile bool button2Flag = false;

void IRAM_ATTR button1ISR() {
  button1Flag = true;
}

void IRAM_ATTR button2ISR() {
  button2Flag = true;
}

// =================================
// MUSICAL NOTES
// =================================

#define C5 523
#define D5 587
#define E5 659
#define F5 698
#define G5 784
#define A5 880
#define B5 988

struct NoteStep {
  int frequency;
  int duration;
  byte ledPattern;
};

void playNextNote();
void updateMusic();

void startSong(
  const NoteStep* song,
  int length,
  const char* line1,
  const char* line2
);

// =================================
// SONG 1: JINGLE BELLS
// =================================

const NoteStep jingle[] = {
  {E5, 250, 0b0001},
  {E5, 250, 0b0010},
  {E5, 500, 0b0100},

  {E5, 250, 0b1000},
  {E5, 250, 0b0001},
  {E5, 500, 0b0010},

  {E5, 250, 0b0100},
  {G5, 250, 0b0010},
  {C5, 350, 0b0001},
  {D5, 350, 0b0010},
  {E5, 400, 0b0100},

  {F5, 250, 0b1000},
  {F5, 250, 0b0001},
  {F5, 250, 0b0010},
  {F5, 250, 0b0100},

  {E5, 250, 0b1000},
  {E5, 250, 0b0001},
  {E5, 250, 0b0010},
  {E5, 250, 0b0100},

  {D5, 250, 0b1000},
  {D5, 250, 0b0001},
  {E5, 300, 0b0010},
  {D5, 300, 0b0100},
  {G5, 700, 0b1111}
};

// =================================
// SONG 2: WE WISH YOU A MERRY CHRISTMAS
// =================================


const NoteStep christmas[] = {
  // We Wish You a Merry Christmas
  {C5, 300, 0b0001},
  {F5, 300, 0b0010},
  {F5, 200, 0b0100},
  {G5, 200, 0b1000},
  {F5, 200, 0b0001},
  {E5, 200, 0b0010},
  {D5, 300, 0b0100},

  {D5, 300, 0b1000},
  {D5, 300, 0b0001},
  {G5, 300, 0b0010},
  {G5, 200, 0b0100},
  {A5, 200, 0b1000},
  {G5, 200, 0b0001},
  {F5, 200, 0b0010},
  {E5, 300, 0b0100},

  {C5, 300, 0b1000},
  {C5, 300, 0b0001},
  {A5, 300, 0b0010},
  {A5, 200, 0b0100},
  {B5, 200, 0b1000},
  {A5, 200, 0b0001},
  {G5, 200, 0b0010},
  {F5, 300, 0b0100},
  {D5, 300, 0b1000},

  {A5, 250, 0b0001},  // And
  {A5, 250, 0b0010},  // a
  {A5, 250, 0b0100},  // Hap
  {B5, 300, 0b1000},  // -py
  {G5, 250, 0b0001},  // New
  {F5, 450, 0b0010},  // Year 
};


// =================================
// MUSIC CONTROL
// =================================

const NoteStep* currentSong = nullptr;

int songLength = 0;
int currentNote = 0;

bool playing = false;

unsigned long noteStart = 0;

// =================================
// LED CONTROL
// =================================

void setLEDs(byte pattern) {
  for (int i = 0; i < 4; i++) {
    if (pattern & (1 << i)) {
      analogWrite(leds[i], LED_BRIGHTNESS);
    } else {
      analogWrite(leds[i], 0);
    }
  }
}

void stopLEDs() {
  for (int i = 0; i < 4; i++) {
    analogWrite(leds[i], 0);
  }
}

// =================================
// JOYSTICK STEPPER CONTROL
// =================================

void controlStepper() {

  bool buttonState = digitalRead(joystickSW);

  // Detect a new joystick pushbutton press
  if (lastJoystickButton == HIGH &&
      buttonState == LOW &&
      millis() - lastJoystickPress > 250) {

    motorRunning = !motorRunning;
    lastJoystickPress = millis();

    if (motorRunning) {
      stepper.enableOutputs();
      stepper.setSpeed(SLOW_SPEED);

      Serial.println("Stepper motor ON");
    } else {
      stepper.setSpeed(0);
      stepper.disableOutputs();

      Serial.println("Stepper motor OFF");
    }
  }

  lastJoystickButton = buttonState;

  // Run continuously at a fixed slow speed
  // Joystick X-axis doesn't change motor operation
  if (motorRunning) {
    stepper.runSpeed();
  }
}

// START SONG

void startSong(
  const NoteStep* song,
  int length,
  const char* line1,
  const char* line2
) {

  currentSong = song;
  songLength = length;
  currentNote = 0;
  playing = true;

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print(line1);

  lcd.setCursor(0, 1);
  lcd.print(line2);

  playNextNote();
}

// =================================
// PLAY NEXT NOTE
// =================================

void playNextNote() {

  if (currentNote >= songLength) {

    playing = false;

    noTone(buzzer);
    stopLEDs();

    lcd.clear();

    lcd.setCursor(0, 0);
    lcd.print("Merry Christmas");

    lcd.setCursor(0, 1);
    lcd.print("Select a Song");

    return;
  }

  NoteStep step = currentSong[currentNote];

  setLEDs(step.ledPattern);

  if (step.frequency > 0) {
    tone(buzzer, step.frequency, step.duration - 20);
  } else {
    noTone(buzzer);
  }

  noteStart = millis();
}

// =================================
// MUSIC TIMER
// =================================

void updateMusic() {

  if (!playing) return;

  unsigned long currentTime = millis();

  if (currentTime - noteStart >=
      currentSong[currentNote].duration) {

    currentNote++;
    playNextNote();
  }
}

// =================================
// BUTTON DEBOUNCING
// =================================

unsigned long lastButton1 = 0;
unsigned long lastButton2 = 0;

const unsigned long debounceDelay = 200;

void checkButtons() {

  bool press1;
  bool press2;

  noInterrupts();
  press1 = button1Flag;
  press2 = button2Flag;
  button1Flag = false;
  button2Flag = false;
  interrupts();

  if (press1 && millis() - lastButton1 > debounceDelay) {

    lastButton1 = millis();

    startSong(
      jingle,
      sizeof(jingle) / sizeof(jingle[0]),
      "Merry Christmas",
      "Jingle Bells"
    );
  }

  if (press2 && millis() - lastButton2 > debounceDelay) {

    lastButton2 = millis();

    startSong(
      christmas,
      sizeof(christmas) / sizeof(christmas[0]),
      "Christmas Song",
      "We Wish You..."
    );
  }
}

// =================================
// SETUP
// =================================

void setup() {

  Serial.begin(115200);

  // LEDs
  for (int i = 0; i < 4; i++) {
    pinMode(leds[i], OUTPUT);
    analogWrite(leds[i], 0);
  }

  // Song buttons
  pinMode(button1, INPUT_PULLUP);
  pinMode(button2, INPUT_PULLUP);

  attachInterrupt(
    digitalPinToInterrupt(button1),
    button1ISR,
    FALLING
  );

  attachInterrupt(
    digitalPinToInterrupt(button2),
    button2ISR,
    FALLING
  );

  // Buzzer
  pinMode(buzzer, OUTPUT);

  // Joystick
  pinMode(joystickX, INPUT);
  pinMode(joystickSW, INPUT_PULLUP);

  // Stepper driver
  stepper.setMaxSpeed(300);
  stepper.setSpeed(SLOW_SPEED);
  stepper.disableOutputs();

  // LCD
  Wire.begin(21, 22);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("Merry Christmas");

  lcd.setCursor(0, 1);
  lcd.print("Press a Button");

  Serial.println("Christmas Music Box Ready!");
}

// MAIN LOOP

void loop() {

  checkButtons();

  updateMusic();

  controlStepper();
}
