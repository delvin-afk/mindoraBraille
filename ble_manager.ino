void reconnectIfNeeded() {
  static unsigned long lastReconnectAttempt = 0;
  unsigned long now = millis();

  if (!bleKeyboard.isConnected() && now - lastReconnectAttempt > 5000) {
    debugLog("BLE disconnected → restarting advertising...");
    bleKeyboard.end();
    delay(50);
    bleKeyboard.begin();
    lastReconnectAttempt = now;
    prevConnected = false;
  }
}
