void setup_audio() {
  pinMode(audio_busy_pin, INPUT_PULLUP);
  audio_serial.begin(9600);
  delay(1500);
  player.begin(audio_serial, false, false);
  player.volume(20);
  delay(200);
}

void announce_mode() {
  // /mp3/0028.mp3 Testare, 0027.mp3 Invatare, 0029.mp3 Scriere libera.
  const byte tracks[mode_count] = {28, 27, 29};
  // A new play command replaces the current track without waiting for BUSY.
  player.playMp3Folder(tracks[mode]);
}

// BUSY is LOW during playback, HIGH when playback has stopped.
bool cancel_playback() {
  poll_button(repeat_button);
  if (!hold_pending) return false;
  player.stop();
  return true;
}

void play_sound(byte track) {
  if (hold_pending) return;
  audio_failed = false;
  player.stop();
  delay(200);
  while (audio_serial.available()) audio_serial.read();
  player.playMp3Folder(track);

  // Allow up to 2.5 seconds for playback to start.
  unsigned long started_at = millis();
  while (digitalRead(audio_busy_pin) == HIGH) {
    if (cancel_playback()) return;
    if (millis() - started_at >= 2500) {
      audio_failed = true;
      bluetooth_print("\r\nAudio did not start. Check BUSY and SD.\r\n");
      return;
    }
    delay(1);
  }
  // All recordings are short. Do not wait forever if BUSY gets stuck.
  started_at = millis();
  while (digitalRead(audio_busy_pin) == LOW) {
    if (cancel_playback()) return;
    if (millis() - started_at >= 15000) {
      player.stop();
      audio_failed = true;
      bluetooth_print("\r\nAudio timeout.\r\n");
      return;
    }
    delay(1);
  }
}
