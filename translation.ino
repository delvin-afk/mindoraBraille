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
  // Mode switches
  if (dots == NUMBER_MODE_STR)    { opMode = NUMBER_MODE;      return OPMODE_CONST; }
  if (dots == CONTRA_MODE_5_STR)  { opMode = CONTRA_MODE_5;    return OPMODE_CONST; }
  if (dots == CONTRA_MODE_4_5_6_STR) { opMode = CONTRA_MODE_4_5_6; return OPMODE_CONST; }
  if (dots == CONTRA_MODE_4_STR)  { opMode = CONTRA_MODE_4;    return OPMODE_CONST; }
  if (dots == CONTRA_MODE_4_5_STR) { opMode = CONTRA_MODE_4_5; return OPMODE_CONST; }
  if (dots == CONTRA_MODE_4_6_STR) { opMode = CONTRA_MODE_4_6; return OPMODE_CONST; }
  if (dots == CONTRA_MODE_5_6_STR) { opMode = CONTRA_MODE_5_6; return OPMODE_CONST; }
  if (dots == CONTRA_MODE_6_STR)  { opMode = CONTRA_MODE_6;    return OPMODE_CONST; }

  // Character decoding per current mode
  if (opMode == NORMAL_MODE)    return fromDotsToCharsInNormalMode(dots.c_str());
  if (opMode == NUMBER_MODE)    return fromDotsToNumbersInNumMode(dots.c_str());
  if (opMode == CONTRA_MODE_5)  return fromDotsToSpecialCharInContra5(dots.c_str());
  if (opMode == CONTRA_MODE_4_5_6) return fromDotsToSpecialCharInContra456(dots.c_str());
  if (opMode == CONTRA_MODE_4)  return fromDotsToSpecialCharInContra4(dots.c_str());
  if (opMode == CONTRA_MODE_4_5) return fromDotsToSpecialCharInContra45(dots.c_str());
  if (opMode == CONTRA_MODE_4_6) return fromDotsToSpecialCharInContra46(dots.c_str());
  if (opMode == CONTRA_MODE_5_6) return fromDotsToSpecialCharInContra56(dots.c_str());
  if (opMode == CONTRA_MODE_6)  return fromDotsToSpecialCharInContra6(dots.c_str());

  return "";
}
