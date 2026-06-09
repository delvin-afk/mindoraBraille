void debugLog(String msg) {
  if (DEBUG) Serial.println(msg);
}

void resetMode() {
  opMode = NORMAL_MODE;
}

void resetWordToBeTyped() {
  wordTrackerTemp = "";
  wordToBeTypedTracker = "";
}

bool wordEndsWithSpace(const String& word) {
  if (word.length() == 0) return false;
  return (word.charAt(word.length() - 1) == ' ');
}

void addDot(char dot) {
  otherDotsPressed = true;

  if (brailleBuffer.indexOf(dot) != -1) return;
  int i = 0;
  while (i < brailleBuffer.length() && brailleBuffer[i] < dot) {
    i++;
  }
  brailleBuffer = brailleBuffer.substring(0, i) + dot + brailleBuffer.substring(i);
}

void safeType(const String& text) {
  for (int i = 0; i < text.length(); i++) {
    bleKeyboard.print(text[i]);
    delay(8);
  }
  if (text.length() > 5) {
    delay(30);
  }
}

bool isNumberString(const String& s) {
  for (int i = 0; i < s.length(); i++) {
    if (!isDigit(s[i])) return false;
  }
  return true;
}

String removeLastChar(const String& word) {
  if (word.length() == 0) return "";
  return word.substring(0, word.length() - 1);
}

void vibrateDevice() {
  digitalWrite(FEEDBACK_PIN, HIGH);
  vibStartTime = millis();
  vibrationState = true;
}
