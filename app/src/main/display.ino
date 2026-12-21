void setup_display() {
  Wire.begin();
  Wire.setWireTimeout(25000, true);
  delay(500);
  Wire.beginTransmission(0x3C);
  if (Wire.endTransmission() != 0) {
    bluetooth_print("OLED unavailable\r\n");
    return;
  }
  oled.setI2CAddress(0x3C << 1);
  oled.begin();
  oled.setFont(u8x8_font_chroma48medium8_r);
  Wire.setWireTimeout(25000, true);
  oled_ready = true;
}

void show_dots() {
  if (selected_dots == 0) {
    oled.print('-');
    return;
  }
  for (byte dot = 0; dot < 6; dot++) {
    if (selected_dots & (1U << dot)) oled.print(dot + 1);
  }
}

void show_screen() {
  if (!oled_ready) return;
  oled.clearDisplay();
  oled.setCursor(0, 0);
  if (showing_result) {
    if (answer_correct) oled.print("CORECT");
    else oled.print("INCORECT");
    oled.setCursor(0, 2);
    oled.print("Litera: ");
    oled.print(char('A' + target_letter));
    oled.setCursor(0, 4);
    oled.print("Timp: ");
    oled.print(answer_time_ms / 1000);
    oled.print('.');
    oled.print((answer_time_ms % 1000) / 100);
    oled.print(" s");
    oled.setCursor(0, 6);
    oled.print("OK: continua");
  } else {
    oled.print("TEST BRAILLE");
    oled.setCursor(0, 2);
    oled.print("Puncte: ");
    show_dots();
    oled.setCursor(0, 4);
    oled.print("OK: confirma");
  }

  if (audio_failed) {
    oled.setCursor(0, 7);
    oled.print("Audio? MOD");
  }
}
