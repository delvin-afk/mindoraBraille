int dotDistance(const char* typed, const char* reference) {
  int distance = 0;
  int i = 0, j = 0;

  while (typed[i] && reference[j]) {
    if (typed[i] != reference[j]) distance++;
    i++;
    j++;
  }
  distance += strlen(typed + i) + strlen(reference + j);
  return distance;
}

float similarityScore(const char* typed, const char* reference) {
  int distance = dotDistance(typed, reference);
  int maxLen = max(strlen(typed), strlen(reference));
  if (maxLen == 0) return 0.0f;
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
    return closest;
  } else {
    return "";
  }
}

const char* predictACharFromError(const char* brailleBuffer) {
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
      return "";
  }
}
