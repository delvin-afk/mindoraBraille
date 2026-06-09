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
void ARDUINO_ISR_ATTR detectSpecialKey() {
  actPressed = false;
  specialKeyPressed = true;
}
