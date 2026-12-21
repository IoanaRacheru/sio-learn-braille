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

bool hold_handled = false;
unsigned long pressed_at;

// Also poll white during playback so a hold can interrupt a busy player.
int poll_button(byte index) {
  unsigned long now = millis();
  bool reading = digitalRead(button_pins[index]);
  if (reading != last_reading[index]) {
    last_reading[index] = reading;
    changed_at[index] = now;
  }
  if (now - changed_at[index] < 30) return -1;
  if (reading != button_state[index]) {
    button_state[index] = reading;
    if (index != repeat_button) return reading == LOW ? index : -1;
    if (reading == LOW) {
      pressed_at = changed_at[index];
      hold_handled = false;
    } else if (!hold_handled) {
      if (changed_at[index] - pressed_at < hold_ms) return repeat_button;
      hold_pending = true;
    }
  }
  if (index == repeat_button && reading == LOW && !hold_handled &&
      now - pressed_at >= hold_ms) {
    hold_handled = true;
    hold_pending = true;
  }
  return -1;
}

int read_button() {
  int button = poll_button(repeat_button);
  if (hold_pending) {
    hold_pending = false;
    return hold_event;
  }
  if (button != -1) return button;
  for (byte index = 0; index < 8; index++) {
    if (index == repeat_button) continue;
    button = poll_button(index);
    if (button != -1) return button;
  }
  return -1;
}
