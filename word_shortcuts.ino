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
    if (shortCut == "acr") return " across ";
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
    if (shortCut == "myf") return " myself ";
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
