void pressEnter() {
  if (bleKeyboard.isConnected()) {
    if (askingUserSysSuggestion) {
      clearASegmentOfString(doYouMeanVar.length());
      delay(100);
      safeType(predFromError);
      delay(50);
      askingUserSysSuggestion = false;
      predFromError = "";
      doYouMeanVar = "";
    } else {
      bleKeyboard.write(KEY_RETURN);
      delay(50);
      bleKeyboard.releaseAll();
    }
    brailleBuffer = "";
  }
}

void pressBackSpace() {
  if (bleKeyboard.isConnected()) {
    if (askingUserSysSuggestion) {
      clearASegmentOfString(doYouMeanVar.length());
      delay(100);
      askingUserSysSuggestion = false;
      predFromError = "";
      doYouMeanVar = "";
    }
    bleKeyboard.write(KEY_BACKSPACE);
    delay(50);
    bleKeyboard.releaseAll();
    brailleBuffer = "";
  }
}

void pressSpace() {
  if (bleKeyboard.isConnected()) {
    if (askingUserSysSuggestion) {
      if (doYouMeanVar.startsWith(ERROR_PRED_SUGGESTION)) {
        clearASegmentOfString(doYouMeanVar.length());
        delay(100);
        safeType(predFromError);
        delay(50);
      }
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
        delay(50);
      } else {
        bleKeyboard.print(" ");
        delay(50);
      }
    }
  }
}

void pressNewLine() {
  if (bleKeyboard.isConnected()) {
    if (askingUserSysSuggestion) {
      clearASegmentOfString(doYouMeanVar.length());
      delay(100);
      safeType(predFromError);
      delay(50);
      askingUserSysSuggestion = false;
      predFromError = "";
      doYouMeanVar = "";
    } else {
      resetMode();
      bleKeyboard.print("\n");
      delay(50);
    }
    brailleBuffer = "";
  }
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

void clearASegmentOfString(int numOfCharToClear) {
  if (bleKeyboard.isConnected()) {
    for (int i = 0; i < numOfCharToClear; i++) {
      bleKeyboard.write(KEY_BACKSPACE);
      delay(5);
    }
    bleKeyboard.releaseAll();
  }
}
