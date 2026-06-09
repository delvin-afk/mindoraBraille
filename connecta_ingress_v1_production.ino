#include <BleKeyboard.h>

//Custom Types
// Define the struct
struct BrailleRepreAndSymbol {
  const char* symbol;       // e.g. "a", "ch", "out", ","
  const char* brailleDots;  // e.g. "1", "16", "1256", "2"
};


//Function Prototypes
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
void clearASegmentOfString(int numOfCharToClear);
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
// 📌 Operation Modes
// =============================
// Normal text, numbers, contractions
#define NORMAL_MODE 2001
#define NUMBER_MODE 2003
#define NUMBER_MODE_STR "3456"

// Contraction Modes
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

//Functional Constants
#define OPMODE_CONST "OpMode"
#define NEW_LINE_CONST "1"
#define DELETE_CONST "4"
#define ENTER_CONST "2"
#define SPACE_CONST ""

// =============================
// 📌 Global State
// =============================
#define ERROR_PRED_SUGGESTION " You mean "

volatile bool actPressed = false;
String brailleBuffer = "";

//State to work on reconnection
bool prevConnected = false;

//Special RAM State for loop function
const char* typedChar = "";
String toBeAddedToWordTracker = "";
String repreWord = "";
String predFromError = "";

String doYouMeanVar = "";

//Requesting User to act on suggestion
bool askingUserSysSuggestion = false;

// Track current word for contractions
String wordToBeTypedTracker = "";

// Track current mode
int opMode = NORMAL_MODE;

//Special Keys
volatile bool specialKeyPressed = false;

//Vibration states
unsigned long vibStartTime = 0;
bool vibrationState = false;
#define VIBRATION_TIME_CONST  100

// =======================
// ⏱️ Lockout config
// =======================
#define LOCKOUT_DELAY 300  // ms (adjust as needed)

// Track last press times
unsigned long lastSpecialKeyPress = 0;
unsigned long now = 0;


// =============================
// 📌 BLE Keyboard Setup
// =============================
BleKeyboard bleKeyboard("Connecta ..In", "Connecta Engineering", 100);

// ===============================
// Essential Word to Braille maps
// ===============================

/**
 * Lookup a symbol by its brailleDots in any given array
 * @param dots the braille dots string to search (e.g. "145")
 * @param dict the array of BrailleRepreAndSymbol
 * @param dictSize number of elements in the array
 * @return pointer to symbol string if found, "" if not found
// Example of use 
// Letters
BrailleRepreAndSymbol brailleLetters[] = {
    {"a", "1"},
    {"b", "12"},
    {"c", "14"},
    {"d", "145"},
    {"e", "15"}
};
const int lettersSize = sizeof(brailleLetters) / sizeof(brailleLetters[0]);

  // Lookup in letters
    const char* result1 = lookupSymbol("145", brailleLetters, lettersSize);
    Serial.println(result1);  // prints "d"

**/

const char* lookupSymbol(const char* dots, const BrailleRepreAndSymbol* dict, int dictSize) {
  for (int i = 0; i < dictSize; i++) {
    if (strcmp(dict[i].brailleDots, dots) == 0) {
      return dict[i].symbol;
    }
  }
  return "";  // empty if not found
}

const char* lookupBrailleDots(const char* symbol, const BrailleRepreAndSymbol* dict, int dictSize) {
  for (int i = 0; i < dictSize; i++) {
    if (strcmp(dict[i].symbol, symbol) == 0) {
      return dict[i].brailleDots;
    }
  }
  return "";  // empty if not found
}

//Special Function for getting the size of array
//Example use    size_t capitalSize = getArraySize(brailleCapitalLetters);
template<typename T, size_t N>
constexpr size_t getArraySize(T (&)[N]) {
  return N;
}

// Map: character → dots
const BrailleRepreAndSymbol wordOrCharToBrailleNormMode[] = {
  // Letters
  { "a", "1" },
  { "b", "12" },
  { "c", "14" },
  { "d", "145" },
  { "e", "15" },
  { "f", "124" },
  { "g", "1245" },
  { "h", "125" },
  { "i", "24" },
  { "j", "245" },
  { "k", "13" },
  { "l", "123" },
  { "m", "134" },
  { "n", "1345" },
  { "o", "135" },
  { "p", "1234" },
  { "q", "12345" },
  { "r", "1235" },
  { "s", "234" },
  { "t", "2345" },
  { "u", "136" },
  { "v", "1236" },
  { "w", "2456" },
  { "x", "1346" },
  { "y", "13456" },
  { "z", "1356" },

  // Punctuation
  { ",", "2" },
  { ";", "23" },
  { ":", "25" },
  { ".", "26" },
  { "?", "236" },
  { ".", "256" },
  { "!", "235" },
  { "-", "36" },
  { "\"", "356" },  // one version
  { "\"", "236" },  // duplicate case (careful!)

  //Strong contractions part and whole word
  { "and ", "12346" },
  { "for ", "123456" },
  { "of ", "12356" },
  { "the ", "2346" },
  { "with ", "23456" },

  // Words (strong signs)
  { "child ", "16" },
  { "shall ", "146" },
  { "this ", "1456" },
  { "which ", "156" },
  { "out ", "1256" },
  { "still ", "34" },

  // Words (lower signs)
  { "be ", "23" },
  { "enough ", "26" },
  { "were ", "2356" },
  { "his ", "236" },
  { "in ", "35" },
  { "was ", "356" },

  // Strong group signs
  { "ch", "16" },
  { "sh", "146" },
  { "th", "1456" },
  { "wh", "156" },
  { "ou", "1256" },
  { "st", "34" },
  { "gh", "126" },
  { "ed", "1246" },
  { "er", "12456" },
  { "ow", "246" },
  { "ar", "345" },
  { "ing", "346" },

  // Lower group signs
  { "ea", "2" },
  { "con", "25" },
  { "dis", "256" },
  { "en", "26" }
};

// Digits 0–9 mapping
const BrailleRepreAndSymbol wordOrCharToBrailleNumMode[] = {
  { "1", "1" },
  { "2", "12" },
  { "3", "14" },
  { "4", "145" },
  { "5", "15" },
  { "6", "124" },
  { "7", "1245" },
  { "8", "125" },
  { "9", "24" },
  { "0", "245" }
};

// --- Unified Array (math + words only) ---
const BrailleRepreAndSymbol wordOrCharToBrailleInContra5[] = {
  // Math
  { "*", "35" },
  { "+", "235" },
  { "-", "36" },
  { "x", "236" },
  { "/", "34" },
  { "=", "2356" },
  { "(", "126" },
  { ")", "345" },

  // Words
  { " day ", "145" },
  { " ever ", "15" },
  { " father ", "124" },
  { " here ", "125" },
  { " know ", "13" },
  { " lord ", "123" },
  { " mother ", "134" },
  { " name ", "1345" },
  { " one ", "135" },
  { " part ", "1234" },
  { " question ", "12345" },
  { " right ", "1235" },
  { " some ", "234" },
  { " time ", "2345" },
  { " under ", "136" },
  { " work ", "2456" },
  { " young ", "13456" },
  { " there ", "2346" },
  { " character ", "16" },
  { " through ", "1456" },
  { " where ", "156" },
  { " ought ", "1256" }
};

const BrailleRepreAndSymbol wordOrCharToBrailleInContra456[] = {
  // Symbols
  { "#", "1456" },
  { "/", "34" },
  { "\\", "16" },
  { "{", "126" },
  { "}", "345" },

  // Words
  { " cannot ", "14" },
  { " had ", "125" },
  { " many ", "134" },
  { " spirit ", "234" },
  { " world ", "2456" },
  { " their ", "2346" }
};

const BrailleRepreAndSymbol wordOrCharToBrailleInContra4[] = {
  { ">", "345" },
  { "<", "126" },
  { "¢", "14" },
  { "$", "234" },
  { "€", "15" },
  { "£", "123" },
  { "&", "12346" },
  { "@", "1" }
};

const BrailleRepreAndSymbol wordOrCharToBrailleInContra45[] = {
  // Symbols
  { "©", "14" },
  { "™", "2345" },

  // Words
  { " upon ", "136" },
  { " word ", "2456" },
  { " these ", "2346" },
  { " those ", "1456" },
  { " whose ", "156" }
};

const BrailleRepreAndSymbol wordOrCharToBrailleInContra46[] = {
  // Symbols
  { "[", "126" },
  { "]", "345" },
  { "%", "356" },

  // Words
  { "ound ", "145" },
  { "ance ", "15" },
  { "sion ", "1345" },
  { "less ", "234" },
  { "ount ", "2345" }
};

const BrailleRepreAndSymbol wordOrCharToBrailleInContra56[] = {
  { "ence ", "15" },
  { "ong ", "1245" },
  { "ful ", "123" },
  { "tion ", "1345" },
  { "ness ", "234" },
  { "ment ", "2345" },
  { "ity ", "13456" }
};

const BrailleRepreAndSymbol wordOrCharToBrailleInContra6[] = {
  { "A", "1" },
  { "B", "12" },
  { "C", "14" },
  { "D", "145" },
  { "E", "15" },
  { "F", "124" },
  { "G", "1245" },
  { "H", "125" },
  { "I", "24" },
  { "J", "245" },
  { "K", "13" },
  { "L", "123" },
  { "M", "134" },
  { "N", "1345" },
  { "O", "135" },
  { "P", "1234" },
  { "Q", "12345" },
  { "R", "1235" },
  { "S", "234" },
  { "T", "2345" },
  { "U", "136" },
  { "V", "1236" },
  { "W", "2456" },
  { "X", "1346" },
  { "Y", "13456" },
  { "Z", "1356" }
};

//Closeness to which letter or char or number when the combination is wrong
int dotDistance(const char* typed, const char* reference) {
  int distance = 0;
  int i = 0, j = 0;

  // compare dot by dot
  while (typed[i] && reference[j]) {
    if (typed[i] != reference[j]) distance++;
    i++;
    j++;
  }
  // count leftover chars
  distance += strlen(typed + i) + strlen(reference + j);
  return distance;
}

float similarityScore(const char* typed, const char* reference) {
  int distance = dotDistance(typed, reference);
  int maxLen = max(strlen(typed), strlen(reference));
  if (maxLen == 0) return 0.0f;  // avoid division by zero
  return 1.0f - ((float)distance / maxLen);
}

const char* findClosest(const char* typedDots,
                        const BrailleRepreAndSymbol* dict,
                        int dictSize,
                        float threshold = 0.6f) {
  float bestScore = 0.0f;
  const char* closest = "";

  for (int i = 0; i < dictSize; i++) {
    float score = similarityScore(typedDots, dict[i].brailleDots);
    if (score > bestScore) {
      bestScore = score;
      closest = dict[i].symbol;
    }
  }

  if (bestScore >= threshold) {
    return closest;  // good enough match
  } else {
    return "";  // reject if too different
  }
}

//Sizes of Arrays for different modes
const int normalModeArr = getArraySize(wordOrCharToBrailleNormMode);
const int numModeArr = getArraySize(wordOrCharToBrailleNumMode);
const int contra4ModeArr = getArraySize(wordOrCharToBrailleInContra4);
const int contra45ModeArr = getArraySize(wordOrCharToBrailleInContra45);
const int contra46ModeArr = getArraySize(wordOrCharToBrailleInContra46);
const int contra456ModeArr = getArraySize(wordOrCharToBrailleInContra456);
const int contra5ModeArr = getArraySize(wordOrCharToBrailleInContra5);
const int contra56ModeArr = getArraySize(wordOrCharToBrailleInContra56);
const int contra6ModeArr = getArraySize(wordOrCharToBrailleInContra6);

// Wrapper for decode with mode and closest match
const char* predictACharFromError(const char* brailleBuffer) {
  //TODO Optimize We can find the size of the arrays once and plug it in
  switch (opMode) {
    case NORMAL_MODE:
      return findClosest(brailleBuffer, wordOrCharToBrailleNormMode, normalModeArr);

    case NUMBER_MODE:
      return findClosest(brailleBuffer, wordOrCharToBrailleNumMode, numModeArr);

    case CONTRA_MODE_4:
      return findClosest(brailleBuffer, wordOrCharToBrailleInContra4, contra4ModeArr);

    case CONTRA_MODE_4_5:
      return findClosest(brailleBuffer, wordOrCharToBrailleInContra45, contra45ModeArr);

    case CONTRA_MODE_4_6:
      return findClosest(brailleBuffer, wordOrCharToBrailleInContra46, contra46ModeArr);

    case CONTRA_MODE_4_5_6:
      return findClosest(brailleBuffer, wordOrCharToBrailleInContra456, contra456ModeArr);

    case CONTRA_MODE_5:
      return findClosest(brailleBuffer, wordOrCharToBrailleInContra5, contra5ModeArr);

    case CONTRA_MODE_5_6:
      return findClosest(brailleBuffer, wordOrCharToBrailleInContra56, contra56ModeArr);

    case CONTRA_MODE_6:
      return findClosest(brailleBuffer, wordOrCharToBrailleInContra6, contra6ModeArr);

    default:
      return "";  // Unknown mode
  }
}


// =============================
// 📌 Pin Definitions
// =============================
#define DOT_1_1 T4          // D13 
#define DOT_2_1 T0          // D4
#define DOT_3_1 T9          // D32
#define DOT_1_2 T6          // D14
#define DOT_2_2 T7          // D27
#define DOT_3_2 T8          // D33
#define ACT  T5          // D12
#define SPECIAL_KEY_DOT T3  // D15
#define TOUCH_THRESHOLD 30

#define FEEDBACK_PIN 18  //D18


// =============================
// 📌 Debug Support
// =============================
#define DEBUG true
void debugLog(String msg) {
  if (DEBUG) Serial.println(msg);
}

// =============================
// 📌 Helpers
// =============================

// Reset current mode
void resetMode() {
  opMode = NORMAL_MODE;
}

// Reset word tracker
String wordTrackerTemp = "";
void resetWordToBeTyped() {
  //before we reset it capture the word if it has 4 letters
  wordTrackerTemp = "";
  wordToBeTypedTracker = "";
}


// Check if a string ends with space
bool wordEndsWithSpace(const String& word) {
  if (word.length() == 0) return false;
  return (word.charAt(word.length() - 1) == ' ');
}

// Add a dot to braille buffer in sorted order (avoid duplicates)
bool otherDotsPressed = false;
void addDot(char dot) {
  // Trigger a part in the loop
  otherDotsPressed = true;

  if (brailleBuffer.indexOf(dot) != -1) return;
  int i = 0;
  while (i < brailleBuffer.length() && brailleBuffer[i] < dot) {
    i++;
  }
  brailleBuffer = brailleBuffer.substring(0, i) + dot + brailleBuffer.substring(i);
}

//Special functions
//Per Character
void safeType(const String& text) {
  for (int i = 0; i < text.length(); i++) {
    bleKeyboard.print(text[i]);
    delay(8);  // per character delay
  }
  if (text.length() > 5) {
    delay(30);  // extra settle delay after longer words
  }
}

// =============================
// 📌 ISR Handlers
// =============================
void ARDUINO_ISR_ATTR detectDot1() {
  actPressed = false;
  addDot('1');
}
void ARDUINO_ISR_ATTR detectDot2() {
  actPressed = false;
  addDot('2');
}
void ARDUINO_ISR_ATTR detectDot3() {
  actPressed = false;
  addDot('3');
}
void ARDUINO_ISR_ATTR detectDot4() {
  actPressed = false;
  addDot('4');
}
void ARDUINO_ISR_ATTR detectDot5() {
  actPressed = false;
  addDot('5');
}
void ARDUINO_ISR_ATTR detectDot6() {
  actPressed = false;
  addDot('6');
}
void ARDUINO_ISR_ATTR detectAct() {
  if (!actPressed) actPressed = true;
}

//Special Keys or Buttons
void ARDUINO_ISR_ATTR detectSpecialKey() {
  actPressed = false;
  specialKeyPressed = true;
}

//Vibrate Device
void vibrateDevice() {
  digitalWrite(FEEDBACK_PIN, HIGH);
  vibStartTime = millis();
  vibrationState = true;
}


// --- Setup ---
void setup() {
  Serial.begin(9600);
  bleKeyboard.begin();
  //Touch Interrupts
  touchAttachInterrupt(DOT_1_1, detectDot1, TOUCH_THRESHOLD);
  touchAttachInterrupt(DOT_2_1, detectDot2, TOUCH_THRESHOLD);
  touchAttachInterrupt(DOT_3_1, detectDot3, TOUCH_THRESHOLD);
  touchAttachInterrupt(DOT_1_2, detectDot4, TOUCH_THRESHOLD);
  touchAttachInterrupt(DOT_2_2, detectDot5, TOUCH_THRESHOLD);
  touchAttachInterrupt(DOT_3_2, detectDot6, TOUCH_THRESHOLD);
  touchAttachInterrupt(ACT, detectAct, TOUCH_THRESHOLD);
  touchAttachInterrupt(SPECIAL_KEY_DOT, detectSpecialKey, TOUCH_THRESHOLD);

  //Vibration Trigger PIN
  pinMode(FEEDBACK_PIN, OUTPUT);
  //Vibrate to reflect starting
  vibrateDevice();
}


// =============================
// 📌 Key Actions
// =============================

// Press Enter (Return)
void pressEnter() {
  if (bleKeyboard.isConnected()) {
    if (askingUserSysSuggestion) {
      //If its prediction we will delete some chars and type what we want
      clearASegmentOfString(doYouMeanVar.length());
      delay(100);
      //bleKeyboard.print(predFromError);
      safeType(predFromError);
      delay(50);
      //bleKeyboard.releaseAll();

      askingUserSysSuggestion = false;
      predFromError = "";
      doYouMeanVar = "";
    } else {
      bleKeyboard.write(KEY_RETURN);
      delay(50);
      bleKeyboard.releaseAll();
    }
    //Reset Braille Buffer
    brailleBuffer = "";
  }
}

// Press Backspace (Delete)
void pressBackSpace() {
  if (bleKeyboard.isConnected()) {
    // Reset if there is a suggestion not attended
    if (askingUserSysSuggestion) {
      //If its prediction we will delete some chars and type what we want
      clearASegmentOfString(doYouMeanVar.length());
      delay(100);
      askingUserSysSuggestion = false;
      predFromError = "";
      doYouMeanVar = "";
    }

    bleKeyboard.write(KEY_BACKSPACE);
    delay(50);
    bleKeyboard.releaseAll();
    //Reset Braille Buffer
    brailleBuffer = "";
  }
}

// Space Pressed
void pressSpace() {
  if (bleKeyboard.isConnected()) {
    if (askingUserSysSuggestion) {
      //If its prediction we will delete some chars and type what we want
      if (doYouMeanVar.startsWith(ERROR_PRED_SUGGESTION)) {
        clearASegmentOfString(doYouMeanVar.length());
        delay(100);
        //bleKeyboard.print(predFromError);
        safeType(predFromError);
        delay(50);
      }
      //bleKeyboard.releaseAll();

      askingUserSysSuggestion = false;
      predFromError = "";
      doYouMeanVar = "";
    } else {

      resetMode();

      if (!wordToBeTypedTracker.isEmpty()) {
        repreWord = String(fromWordShortcutToFullWord(wordToBeTypedTracker));
      }

      if (!wordToBeTypedTracker.isEmpty() && repreWord != wordToBeTypedTracker) {
        clearASegmentOfString(wordToBeTypedTracker.length());

        safeType(repreWord);
        //bleKeyboard.print(repreWord);
        delay(50);
      } else {

        bleKeyboard.print(" ");
        delay(50);
        //bleKeyboard.releaseAll();
      }
    }
  }
}

// Space Pressed
void pressNewLine() {
  if (bleKeyboard.isConnected()) {
    if (askingUserSysSuggestion) {
      //If its prediction we will delete some chars and type what we want
      clearASegmentOfString(doYouMeanVar.length());
      delay(100);

      safeType(predFromError);
      //bleKeyboard.print(predFromError);
      delay(50);
      //bleKeyboard.releaseAll();

      askingUserSysSuggestion = false;
      predFromError = "";
      doYouMeanVar = "";

    } else {
      resetMode();

      bleKeyboard.print("\n");
      delay(50);
      //bleKeyboard.releaseAll();
    }
    //Reset Braille Buffer
    brailleBuffer = "";
  }
}

//Use Special Keys and Achieve work done
//Helper function for delete
String removeLastChar(const String& word) {
  if (word.length() == 0) return "";  // nothing to remove
  return word.substring(0, word.length() - 1);
}

void specialKeyPress() {
  if (brailleBuffer == SPACE_CONST) {
    pressSpace();
    resetWordToBeTyped();
  } else if (brailleBuffer == NEW_LINE_CONST) {
    pressNewLine();
    resetWordToBeTyped();
  } else if (brailleBuffer == DELETE_CONST) {
    pressBackSpace();
    wordToBeTypedTracker = removeLastChar(wordToBeTypedTracker);
  } else if (brailleBuffer == ENTER_CONST) {
    pressEnter();
    resetWordToBeTyped();
  }
}

// Clear last N characters
void clearASegmentOfString(int numOfCharToClear) {
  if (bleKeyboard.isConnected()) {
    for (int i = 0; i < numOfCharToClear; i++) {
      bleKeyboard.write(KEY_BACKSPACE);
      delay(5);
    }
    bleKeyboard.releaseAll();
  }
}

// =============================
// 📌 BLE Resilience
// =============================
void reconnectIfNeeded() {
  static unsigned long lastReconnectAttempt = 0;
  unsigned long now = millis();

  if (!bleKeyboard.isConnected() && now - lastReconnectAttempt > 5000) {
    debugLog("BLE disconnected → restarting advertising...");
    bleKeyboard.end();
    delay(50);
    bleKeyboard.begin();
    lastReconnectAttempt = now;
    //Reset connection
    prevConnected = false;
  }
}

// =============================
// 📌 Translation Functions
// =============================

// --- Translate Braille Dots to Character ---
const char* fromDotsToCharsInNormalMode(const char* dots) {
  return lookupSymbol(dots, wordOrCharToBrailleNormMode, normalModeArr);
}

const char* fromDotsToNumbersInNumMode(const char* dots) {
  return lookupSymbol(dots, wordOrCharToBrailleNumMode, numModeArr);
}

const char* fromDotsToSpecialCharInContra5(const char* dots) {
  resetMode();
  return lookupSymbol(dots, wordOrCharToBrailleInContra5, contra5ModeArr);
}

const char* fromDotsToSpecialCharInContra456(const char* dots) {
  resetMode();
  return lookupSymbol(dots, wordOrCharToBrailleInContra456, contra456ModeArr);
}

const char* fromDotsToSpecialCharInContra4(const char* dots) {
  resetMode();
  return lookupSymbol(dots, wordOrCharToBrailleInContra4, contra4ModeArr);
}

const char* fromDotsToSpecialCharInContra45(const char* dots) {
  resetMode();
  return lookupSymbol(dots, wordOrCharToBrailleInContra45, contra45ModeArr);
}

const char* fromDotsToSpecialCharInContra46(const char* dots) {
  resetMode();
  return lookupSymbol(dots, wordOrCharToBrailleInContra46, contra46ModeArr);
}

const char* fromDotsToSpecialCharInContra56(const char* dots) {
  resetMode();
  return lookupSymbol(dots, wordOrCharToBrailleInContra56, contra56ModeArr);
}

const char* fromDotsToSpecialCharInContra6(const char* dots) {
  resetMode();
  return lookupSymbol(dots, wordOrCharToBrailleInContra6, contra6ModeArr);
}



const char* translateBrailleToAction(String dots) {
  //Mode Operation Keys
  //Mode Switch
  if (dots == NUMBER_MODE_STR) {
    //Inform Switch of mode
    opMode = NUMBER_MODE;
    return OPMODE_CONST;

  } else if (dots == CONTRA_MODE_5_STR) {

    opMode = CONTRA_MODE_5;
    return OPMODE_CONST;

  } else if (dots == CONTRA_MODE_4_5_6_STR) {

    opMode = CONTRA_MODE_4_5_6;
    return OPMODE_CONST;

  } else if (dots == CONTRA_MODE_4_STR) {

    opMode = CONTRA_MODE_4;
    return OPMODE_CONST;

  } else if (dots == CONTRA_MODE_4_5_STR) {

    opMode = CONTRA_MODE_4_5;
    return OPMODE_CONST;

  } else if (dots == CONTRA_MODE_4_6_STR) {

    opMode = CONTRA_MODE_4_6;
    return OPMODE_CONST;

  } else if (dots == CONTRA_MODE_5_6_STR) {

    opMode = CONTRA_MODE_5_6;
    return OPMODE_CONST;

  } else if (dots == CONTRA_MODE_6_STR) {

    opMode = CONTRA_MODE_6;
    return OPMODE_CONST;
  }


  //Character processing
  if (opMode == NORMAL_MODE) {

    return fromDotsToCharsInNormalMode(dots.c_str());

  } else if (opMode == NUMBER_MODE) {

    return fromDotsToNumbersInNumMode(dots.c_str());

  } else if (opMode == CONTRA_MODE_5) {

    return fromDotsToSpecialCharInContra5(dots.c_str());

  } else if (opMode == CONTRA_MODE_4_5_6) {

    return fromDotsToSpecialCharInContra456(dots.c_str());

  } else if (opMode == CONTRA_MODE_4) {

    return fromDotsToSpecialCharInContra4(dots.c_str());

  } else if (opMode == CONTRA_MODE_4_5) {

    return fromDotsToSpecialCharInContra45(dots.c_str());

  } else if (opMode == CONTRA_MODE_4_6) {

    return fromDotsToSpecialCharInContra46(dots.c_str());

  } else if (opMode == CONTRA_MODE_5_6) {

    return fromDotsToSpecialCharInContra56(dots.c_str());

  } else if (opMode == CONTRA_MODE_6) {

    return fromDotsToSpecialCharInContra6(dots.c_str());
  }

  return "";  // unknown
}

//Word Shortcut to full word
const char* fromWordShortcutToFullWord(String shortCut) {
  int scLen = shortCut.length();
  if (scLen == 1) {

    if (shortCut == "b") return " but ";
    if (shortCut == "c") return " can ";
    if (shortCut == "d") return " do ";
    if (shortCut == "e") return " every ";
    if (shortCut == "f") return " from ";
    if (shortCut == "g") return " go ";
    if (shortCut == "h") return " have ";
    if (shortCut == "j") return " just ";
    if (shortCut == "k") return " knowledge ";
    if (shortCut == "l") return " like ";
    if (shortCut == "m") return " more ";
    if (shortCut == "n") return " not ";
    if (shortCut == "p") return " people ";
    if (shortCut == "q") return " quite ";
    if (shortCut == "r") return " rather ";
    if (shortCut == "s") return " so ";
    if (shortCut == "t") return " that ";
    if (shortCut == "u") return " us ";
    if (shortCut == "v") return " very ";
    if (shortCut == "w") return " will ";
    if (shortCut == "x") return " it ";
    if (shortCut == "y") return " you ";
    if (shortCut == "z") return " as ";

  } else if (scLen == 2) {

    if (shortCut == "ab") return " about ";
    if (shortCut == "ac") return " according ";
    if (shortCut == "af") return " after ";
    if (shortCut == "ag") return " again ";
    if (shortCut == "al") return " also ";
    if (shortCut == "bl") return " blind ";
    if (shortCut == "cd") return " could ";
    if (shortCut == "ei") return " either ";
    if (shortCut == "fr") return " friend ";
    if (shortCut == "gd") return " good ";
    if (shortCut == "hm") return " him ";
    if (shortCut == "xs") return " its ";
    if (shortCut == "xf") return " itself ";
    if (shortCut == "lr") return " letter ";
    if (shortCut == "ll") return " little ";
    if (shortCut == "pd") return " paid ";
    if (shortCut == "qk") return " quick ";
    if (shortCut == "sd") return " said ";
    if (shortCut == "td") return " today ";
    if (shortCut == "tm") return " tomorrow ";
    if (shortCut == "tn") return " tonight ";
    if (shortCut == "wd") return " would ";
    if (shortCut == "yr") return " your ";

  } else if (scLen == 3) {

    if (shortCut == "abv") return " above ";
    if (shortCut == "acr") return " across";
    if (shortCut == "afn") return " afternoon ";
    if (shortCut == "afw") return " afterward ";
    if (shortCut == "alm") return " almost ";
    if (shortCut == "alr") return " already ";
    if (shortCut == "alt") return " altogether ";
    if (shortCut == "alw") return " always ";
    if (shortCut == "bec") return " because ";
    if (shortCut == "bef") return " before ";
    if (shortCut == "beh") return " behind ";
    if (shortCut == "bel") return " below ";
    if (shortCut == "ben") return " beneath ";
    if (shortCut == "bes") return " beside ";
    if (shortCut == "bet") return " between ";
    if (shortCut == "bey") return " beyond ";
    if (shortCut == "brl") return " braille ";
    if (shortCut == "chn") return " children ";
    if (shortCut == "dcv") return " deceive ";
    if (shortCut == "dcl") return " declare ";
    if (shortCut == "fst") return " first ";
    if (shortCut == "grt") return " great ";
    if (shortCut == "hmf") return " himself ";
    if (shortCut == "imm") return " immediate ";
    if (shortCut == "mch") return " much ";
    if (shortCut == "mst") return " must ";
    if (shortCut == "myf") return " must ";
    if (shortCut == "nec") return " necessary ";
    if (shortCut == "nei") return " neither ";
    if (shortCut == "rcv") return " receive ";
    if (shortCut == "rjc") return " rejoice ";
    if (shortCut == "shd") return " should ";
    if (shortCut == "sch") return " such ";
    if (shortCut == "tgr") return " together ";
    if (shortCut == "yrf") return " yourself ";

  } else if (scLen == 4) {

    if (shortCut == "agst") return " against ";
    if (shortCut == "alth") return " although ";
    if (shortCut == "dcvg") return " deceiving ";
    if (shortCut == "dclg") return " declaring ";
    if (shortCut == "herf") return " herself ";
    if (shortCut == "onef") return " oneself ";
    if (shortCut == "perh") return " perhaps ";
    if (shortCut == "rcvg") return " receiving ";
    if (shortCut == "rjcg") return " rejoicing ";
    if (shortCut == "thyf") return " thyself ";
    if (shortCut == "yrvs") return " yourselves ";

  } else if (scLen == 5) {
    if (shortCut == "concv") return " conceive ";
    if (shortCut == "ourvs") return " ourselves ";
    if (shortCut == "percv") return " perceive ";

  } else if (scLen == 6) {
    if (shortCut == "concvg") return " conceiving ";
    if (shortCut == "percvg") return " perceiving ";

  } else if (scLen == 7) {
    if (shortCut == "themvs") return " themselves ";
  }

  return shortCut.c_str();
}

// =============================
// 📌 Main Loop
// =============================

//Vars Closest to Loop func
bool isNumberString(const String& s) {
  for (int i = 0; i < s.length(); i++) {
    if (!isDigit(s[i])) return false;
  }
  return true;
}

void loop() {
  //Handle Vibration State to turn it off when it is done
  if (vibrationState && (millis() - vibStartTime >= VIBRATION_TIME_CONST)) {
    digitalWrite(FEEDBACK_PIN, LOW);
    vibrationState = false;
  }

  //Main Logic
  if (bleKeyboard.isConnected()) {

    //Assign that we have been connected
    if (!prevConnected) prevConnected = true;

    if (actPressed && brailleBuffer != "") {
      actPressed = false;

      typedChar = translateBrailleToAction(brailleBuffer);

      // Handle word tracking for contractions
      if (wordEndsWithSpace(typedChar)) {
        resetWordToBeTyped();
      } else if (typedChar != OPMODE_CONST) {
        //Tracking
        toBeAddedToWordTracker = typedChar;
        toBeAddedToWordTracker.toLowerCase();
        wordToBeTypedTracker += toBeAddedToWordTracker;
      }

      if (typedChar != "" && typedChar != OPMODE_CONST) {
        //Handle suggestions here from the personal Dictionary
        bleKeyboard.print(typedChar);
        delay(50);

      } else if (typedChar == "") {
        //i.e the Error code

        predFromError = String(predictACharFromError(brailleBuffer.c_str()));

        if (predFromError != "") {
          //TODO Request User if they wanted to type that character
          if (isNumberString(predFromError) || predFromError == "*" || predFromError == "#") {
            //bleKeyboard.print(predFromError);  // just print the number
            safeType(predFromError);
            delay(50);

          } else {

            //just print prediction
            safeType(predFromError);
            delay(50);

            //doYouMeanVar = ERROR_PRED_SUGGESTION + predFromError;
            //doYouMeanVar = predFromError;
            //bleKeyboard.print(doYouMeanVar);  // print with hint
            //safeType(doYouMeanVar);
            //delay(100);

            //We offered our suggestion
            //askingUserSysSuggestion = true;
          }

        } else {
          //cause device to vibrate here
          //To reflect Error
          vibrateDevice();
        }
      }

      brailleBuffer = "";  // reset
    } else if (specialKeyPressed) {
      //Space Pressed
      //Assign now
      now = millis();
      if (now - lastSpecialKeyPress > LOCKOUT_DELAY) {
        lastSpecialKeyPress = now;
        specialKeyPress();
      } else {
        //Force Reset
        specialKeyPressed = false;
      }
    }

    //Reset the user does want our option, done this way to prevent this running as an interrupt
    if (otherDotsPressed) {
      // Reset if there is a suggestion not attended
      if (askingUserSysSuggestion) {
        //If its prediction failure we will delete some chars and type what we want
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
