#include <BleKeyboard.h>

// Custom Types
struct BrailleRepreAndSymbol {
  const char* symbol;
  const char* brailleDots;
};

// Function Prototypes
void clearASegmentOfString(int numOfCharToClear);
const char* predictACharFromError(const char* brailleBuffer);
void resetMode();
void resetWordToBeTyped();
bool wordEndsWithSpace(const String& word);
void addDot(char dot);

void ARDUINO_ISR_ATTR detectDot1();
void ARDUINO_ISR_ATTR detectDot2();
void ARDUINO_ISR_ATTR detectDot3();
void ARDUINO_ISR_ATTR detectDot4();
void ARDUINO_ISR_ATTR detectDot5();
void ARDUINO_ISR_ATTR detectDot6();
void ARDUINO_ISR_ATTR detectAct();
void ARDUINO_ISR_ATTR detectSpecialKey();

void pressEnter();
void pressBackSpace();
void pressSpace();
void pressNewLine();
String removeLastChar(const String& word);
void specialKeyPress();
void safeType(const String& text);

void reconnectIfNeeded();

const char* fromDotsToCharsInNormalMode(const char* dots);
const char* fromDotsToNumbersInNumMode(const char* dots);
const char* fromDotsToSpecialCharInContra5(const char* dots);
const char* fromDotsToSpecialCharInContra456(const char* dots);
const char* fromDotsToSpecialCharInContra4(const char* dots);
const char* fromDotsToSpecialCharInContra45(const char* dots);
const char* fromDotsToSpecialCharInContra46(const char* dots);
const char* fromDotsToSpecialCharInContra56(const char* dots);
const char* fromDotsToSpecialCharInContra6(const char* dots);
const char* translateBrailleToAction(String dots);
const char* fromWordShortcutToFullWord(String shortCut);
bool isNumberString(const String& s);

void vibrateDevice();

// =============================
// Operation Modes
// =============================
#define NORMAL_MODE 2001
#define NUMBER_MODE 2003
#define NUMBER_MODE_STR "3456"

#define CONTRA_MODE_4 4
#define CONTRA_MODE_4_STR "4"
#define CONTRA_MODE_4_5 45
#define CONTRA_MODE_4_5_STR "45"
#define CONTRA_MODE_4_6 46
#define CONTRA_MODE_4_6_STR "46"
#define CONTRA_MODE_4_5_6 456
#define CONTRA_MODE_4_5_6_STR "456"
#define CONTRA_MODE_5 5
#define CONTRA_MODE_5_STR "5"
#define CONTRA_MODE_5_6 56
#define CONTRA_MODE_5_6_STR "56"
#define CONTRA_MODE_6 6
#define CONTRA_MODE_6_STR "6"

// Functional Constants
#define OPMODE_CONST "OpMode"
#define NEW_LINE_CONST "1"
#define DELETE_CONST "4"
#define ENTER_CONST "2"
#define SPACE_CONST ""

// =============================
// Global State
// =============================
#define ERROR_PRED_SUGGESTION " You mean "

volatile bool actPressed = false;
String brailleBuffer = "";

bool prevConnected = false;

const char* typedChar = "";
String toBeAddedToWordTracker = "";
String repreWord = "";
String predFromError = "";
String doYouMeanVar = "";

bool askingUserSysSuggestion = false;
String wordToBeTypedTracker = "";
int opMode = NORMAL_MODE;

volatile bool specialKeyPressed = false;

unsigned long vibStartTime = 0;
bool vibrationState = false;
#define VIBRATION_TIME_CONST 100

#define LOCKOUT_DELAY 300
unsigned long lastSpecialKeyPress = 0;
unsigned long now = 0;

bool otherDotsPressed = false;
String wordTrackerTemp = "";

// =============================
// BLE Keyboard
// =============================
BleKeyboard bleKeyboard("Connecta ..In", "Connecta Engineering", 100);

// =============================
// Pin Definitions
// =============================
#define DOT_1_1 T4
#define DOT_2_1 T0
#define DOT_3_1 T9
#define DOT_1_2 T6
#define DOT_2_2 T7
#define DOT_3_2 T8
#define ACT T5
#define SPECIAL_KEY_DOT T3
#define TOUCH_THRESHOLD 30
#define FEEDBACK_PIN 18

// =============================
// Debug
// =============================
#define DEBUG true

// =============================
// Setup
// =============================
void setup() {
  Serial.begin(9600);
  bleKeyboard.begin();
  touchAttachInterrupt(DOT_1_1, detectDot1, TOUCH_THRESHOLD);
  touchAttachInterrupt(DOT_2_1, detectDot2, TOUCH_THRESHOLD);
  touchAttachInterrupt(DOT_3_1, detectDot3, TOUCH_THRESHOLD);
  touchAttachInterrupt(DOT_1_2, detectDot4, TOUCH_THRESHOLD);
  touchAttachInterrupt(DOT_2_2, detectDot5, TOUCH_THRESHOLD);
  touchAttachInterrupt(DOT_3_2, detectDot6, TOUCH_THRESHOLD);
  touchAttachInterrupt(ACT, detectAct, TOUCH_THRESHOLD);
  touchAttachInterrupt(SPECIAL_KEY_DOT, detectSpecialKey, TOUCH_THRESHOLD);
  pinMode(FEEDBACK_PIN, OUTPUT);
  vibrateDevice();
}

// =============================
// Main Loop
// =============================
void loop() {
  if (vibrationState && (millis() - vibStartTime >= VIBRATION_TIME_CONST)) {
    digitalWrite(FEEDBACK_PIN, LOW);
    vibrationState = false;
  }

  if (bleKeyboard.isConnected()) {
    if (!prevConnected) prevConnected = true;

    if (actPressed && brailleBuffer != "") {
      actPressed = false;

      typedChar = translateBrailleToAction(brailleBuffer);

      if (wordEndsWithSpace(typedChar)) {
        resetWordToBeTyped();
      } else if (typedChar != OPMODE_CONST) {
        toBeAddedToWordTracker = typedChar;
        toBeAddedToWordTracker.toLowerCase();
        wordToBeTypedTracker += toBeAddedToWordTracker;
      }

      if (typedChar != "" && typedChar != OPMODE_CONST) {
        bleKeyboard.print(typedChar);
        delay(50);
      } else if (typedChar == "") {
        predFromError = String(predictACharFromError(brailleBuffer.c_str()));

        if (predFromError != "") {
          safeType(predFromError);
          delay(50);
        } else {
          vibrateDevice();
        }
      }

      brailleBuffer = "";
    } else if (specialKeyPressed) {
      now = millis();
      if (now - lastSpecialKeyPress > LOCKOUT_DELAY) {
        lastSpecialKeyPress = now;
        specialKeyPress();
      } else {
        specialKeyPressed = false;
      }
    }

    if (otherDotsPressed) {
      if (askingUserSysSuggestion) {
        clearASegmentOfString(doYouMeanVar.length());
        delay(100);
        askingUserSysSuggestion = false;
        predFromError = "";
        doYouMeanVar = "";
      }
      otherDotsPressed = false;
    }
  } else {
    if (prevConnected) {
      reconnectIfNeeded();
    }
  }
}
