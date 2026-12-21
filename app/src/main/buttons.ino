bool last_reading[8];
bool button_state[8];
unsigned long changed_at[8];

void setup_buttons() {
  for (byte index = 0; index < 8; index++) {
    pinMode(button_pins[index], INPUT_PULLUP);
    last_reading[index] = HIGH;
    button_state[index] = HIGH;
  }
}

// Returns 0-5 for dots, 6 for Repeat, 7 for OK, or -1 if nothing was pressed.
int read_button() {
  for (byte index = 0; index < 8; index++) {
    bool reading = digitalRead(button_pins[index]);
    if (reading != last_reading[index]) {
      last_reading[index] = reading;
      changed_at[index] = millis();
    }
    // Wait for a stable contact, then report only the press, not the release.
    if (millis() - changed_at[index] < 30) continue;
    if (reading == button_state[index]) continue;
    button_state[index] = reading;
    if (reading == LOW) return index;
  }
  return -1;
}
