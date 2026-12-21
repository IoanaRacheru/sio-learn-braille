void setup_audio() {
  pinMode(audio_busy_pin, INPUT_PULLUP);
  audio_serial.begin(9600);
  delay(1500);
  player.begin(audio_serial, false, false);
  player.volume(20);
  delay(200);
}

// BUSY is LOW during playback, HIGH when playback has stopped.
// This simple version waits here while a message is playing.
void play_sound(byte track) {
  audio_failed = false;
  player.stop();
  delay(200);
  while (audio_serial.available()) audio_serial.read();
  player.playMp3Folder(track);

  // Allow up to 2.5 seconds for playback to start.
  unsigned long started_at = millis();
  while (digitalRead(audio_busy_pin) == HIGH) {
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
    if (millis() - started_at >= 15000) {
      player.stop();
      audio_failed = true;
      bluetooth_print("\r\nAudio timeout.\r\n");
      return;
    }
    delay(1);
  }
}
