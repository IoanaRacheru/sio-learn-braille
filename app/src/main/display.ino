void setup_display() {
  Wire.begin();
  Wire.setWireTimeout(25000, true);
  delay(500);
  Wire.beginTransmission(0x3C);
  if (Wire.endTransmission() == 0) {
    oled.setI2CAddress(0x3C << 1);
    oled.begin();
    oled.setFont(u8x8_font_chroma48medium8_r);
    oled_ready = true;
  } else {
    Wire.beginTransmission(0x27);
    if (Wire.endTransmission() == 0) {
      lcd.init();
      lcd.backlight();
      lcd_ready = true;
    } else {
      bluetooth_print("Display unavailable\r\n");
    }
  }
  Wire.setWireTimeout(25000, true);
}

void format_dots(byte mask, char* dots) {
  if (!mask) *dots++ = '-';
  for (byte dot = 0; dot < 6; dot++) {
    if (mask & (1U << dot)) *dots++ = '1' + dot;
  }
  *dots = '\0';
}

void display_line(byte row, const char* text) {
  char line[17];
  snprintf_P(line, sizeof(line), PSTR("%-16s"), text);
  if (lcd_ready) {
    lcd.setCursor(0, row);
    lcd.print(line);
  }
  if (oled_ready) {
    oled.setCursor(0, row * 2);
    oled.print(line);
  }
}

void show_screen() {
  char first[17], second[17], dots[7];
  format_dots(selected_dots, dots);
  char letter = 'A' + target_letter;
  const char* top = first;
  if (in_menu) {
    if (mode == testing) strcpy_P(first, PSTR("> Testare"));
    else if (mode == learning) strcpy_P(first, PSTR("> Invatare"));
    else strcpy_P(first, PSTR("> Scriere libera"));
    strcpy_P(second, PSTR("Hold to select"));
  } else if (mode == writing) {
    if (sentence_length) top = sentence;
    else strcpy_P(first, PSTR("Scriere libera"));
    if (sentence_length == sizeof(sentence) - 1) strcpy_P(second, PSTR("Text plin"));
    else if (invalid_input) snprintf_P(second, sizeof(second), PSTR("Invalid: %s"), dots);
    else snprintf_P(second, sizeof(second), PSTR("Puncte: %s"), dots);
  } else if (showing_result) {
    snprintf_P(first, sizeof(first), PSTR("%s %c"), answer_correct ? "CORECT" : "INCORECT", letter);
    if (mode == testing) {
      snprintf_P(second, sizeof(second), PSTR("%lu.%lus OK:urm"), answer_time_ms / 1000,
                 (answer_time_ms % 1000) / 100);
    } else if (answer_correct) {
      snprintf_P(second, sizeof(second), PSTR("Invatate: %d/26"), __builtin_popcountl(learned_letters));
    } else strcpy_P(second, PSTR("Mai incearca"));
    if (audio_failed) strcat_P(first, PSTR(" Aud?"));
  } else {
    if (mode == testing) {
      if (audio_failed) strcpy_P(first, PSTR("Audio? Alb:reia"));
      else strcpy_P(first, PSTR("TEST OK:confirma"));
    } else {
      snprintf_P(first, sizeof(first), PSTR("Invata %c: %s"), letter, alphabet_dots[target_letter]);
    }
    snprintf_P(second, sizeof(second), PSTR("Puncte: %s"), dots);
  }

  // Bluetooth gets the entire line, even when the display shows its tail.
  size_t length = strlen(top);
  display_line(0, length > 16 ? top + length - 16 : top);
  display_line(1, second);
  send_screen(top, second);
}
