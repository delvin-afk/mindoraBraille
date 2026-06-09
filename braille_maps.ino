const char* lookupSymbol(const char* dots, const BrailleRepreAndSymbol* dict, int dictSize) {
  for (int i = 0; i < dictSize; i++) {
    if (strcmp(dict[i].brailleDots, dots) == 0) {
      return dict[i].symbol;
    }
  }
  return "";
}

const char* lookupBrailleDots(const char* symbol, const BrailleRepreAndSymbol* dict, int dictSize) {
  for (int i = 0; i < dictSize; i++) {
    if (strcmp(dict[i].symbol, symbol) == 0) {
      return dict[i].brailleDots;
    }
  }
  return "";
}

template<typename T, size_t N>
constexpr size_t getArraySize(T (&)[N]) {
  return N;
}

// Normal mode: letters, punctuation, strong/lower contractions
const BrailleRepreAndSymbol wordOrCharToBrailleNormMode[] = {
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

  { ",", "2" },
  { ";", "23" },
  { ":", "25" },
  { ".", "26" },
  { "?", "236" },
  { ".", "256" },
  { "!", "235" },
  { "-", "36" },
  { "\"", "356" },
  { "\"", "236" },

  { "and ", "12346" },
  { "for ", "123456" },
  { "of ", "12356" },
  { "the ", "2346" },
  { "with ", "23456" },

  { "child ", "16" },
  { "shall ", "146" },
  { "this ", "1456" },
  { "which ", "156" },
  { "out ", "1256" },
  { "still ", "34" },

  { "be ", "23" },
  { "enough ", "26" },
  { "were ", "2356" },
  { "his ", "236" },
  { "in ", "35" },
  { "was ", "356" },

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

  { "ea", "2" },
  { "con", "25" },
  { "dis", "256" },
  { "en", "26" }
};

// Number mode: digits 0–9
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

// Contraction mode 5: math operators + word signs
const BrailleRepreAndSymbol wordOrCharToBrailleInContra5[] = {
  { "*", "35" },
  { "+", "235" },
  { "-", "36" },
  { "x", "236" },
  { "/", "34" },
  { "=", "2356" },
  { "(", "126" },
  { ")", "345" },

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

// Contraction mode 456: symbols + word signs
const BrailleRepreAndSymbol wordOrCharToBrailleInContra456[] = {
  { "#", "1456" },
  { "/", "34" },
  { "\\", "16" },
  { "{", "126" },
  { "}", "345" },

  { " cannot ", "14" },
  { " had ", "125" },
  { " many ", "134" },
  { " spirit ", "234" },
  { " world ", "2456" },
  { " their ", "2346" }
};

// Contraction mode 4: currency + symbols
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

// Contraction mode 45: symbols + word signs
const BrailleRepreAndSymbol wordOrCharToBrailleInContra45[] = {
  { "©", "14" },
  { "™", "2345" },

  { " upon ", "136" },
  { " word ", "2456" },
  { " these ", "2346" },
  { " those ", "1456" },
  { " whose ", "156" }
};

// Contraction mode 46: symbols + word suffixes
const BrailleRepreAndSymbol wordOrCharToBrailleInContra46[] = {
  { "[", "126" },
  { "]", "345" },
  { "%", "356" },

  { "ound ", "145" },
  { "ance ", "15" },
  { "sion ", "1345" },
  { "less ", "234" },
  { "ount ", "2345" }
};

// Contraction mode 56: word suffixes
const BrailleRepreAndSymbol wordOrCharToBrailleInContra56[] = {
  { "ence ", "15" },
  { "ong ", "1245" },
  { "ful ", "123" },
  { "tion ", "1345" },
  { "ness ", "234" },
  { "ment ", "2345" },
  { "ity ", "13456" }
};

// Contraction mode 6: uppercase letters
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

// Array sizes for each mode
const int normalModeArr  = getArraySize(wordOrCharToBrailleNormMode);
const int numModeArr     = getArraySize(wordOrCharToBrailleNumMode);
const int contra4ModeArr = getArraySize(wordOrCharToBrailleInContra4);
const int contra45ModeArr  = getArraySize(wordOrCharToBrailleInContra45);
const int contra46ModeArr  = getArraySize(wordOrCharToBrailleInContra46);
const int contra456ModeArr = getArraySize(wordOrCharToBrailleInContra456);
const int contra5ModeArr   = getArraySize(wordOrCharToBrailleInContra5);
const int contra56ModeArr  = getArraySize(wordOrCharToBrailleInContra56);
const int contra6ModeArr   = getArraySize(wordOrCharToBrailleInContra6);
