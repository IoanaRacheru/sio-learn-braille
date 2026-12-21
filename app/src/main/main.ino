#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <U8x8lib.h>
#include <SoftwareSerial.h>
#include <DFRobotDFPlayerMini.h>
#include <avr/io.h>

const byte button_pins[] = {2, 3, 4, 9, 8, 7, 5, 6};
const byte repeat_button = 6;   // White button, Arduino D5.
const byte confirm_button = 7;  // Red button, Arduino D6.
const byte audio_busy_pin = A1;

U8X8_SSD1306_128X64_NONAME_HW_I2C oled(U8X8_PIN_NONE);
SoftwareSerial audio_serial(11, 12); // Arduino RX, TX.
DFRobotDFPlayerMini player;

LiquidCrystal_I2C lcd(0x27, 16, 2);
bool lcd_ready = false;
bool oled_ready = false;
bool audio_failed = false;
byte selected_dots = 0;
byte target_letter = 0; // 0 = A, 1 = B, ..., 25 = Z.
bool question_ready = false;
bool showing_result = false;
bool answer_correct = false;
unsigned long answer_started_at = 0;
unsigned long answer_time_ms = 0;

enum Mode { testing, learning, writing, mode_count };
Mode mode = testing;
bool in_menu = true;
bool hold_pending = false;
const int hold_event = 8;
const unsigned long hold_ms = 3500;
unsigned long feedback_started_at;
unsigned long learned_letters = 0; // One bit per completed letter this session.
char sentence[81];
byte sentence_length = 0;
bool invalid_input = false;

void show_menu() {
  show_screen();
  announce_mode();
}

void change_mode() {
  in_menu = !in_menu;
  selected_dots = 0;
  showing_result = false;
  question_ready = false;
  answer_correct = false;
  answer_time_ms = 0;
  audio_failed = false;
  invalid_input = false;
  sentence_length = 0;
  sentence[0] = '\0';
  if (in_menu) show_menu();
  else if (mode == writing) show_screen();
  else start_exercise();
}

void start_exercise() {
  if (mode == learning && showing_result) {
    // A nonzero offset chooses uniformly among the other 25 letters.
    target_letter = (target_letter + random(1, 26)) % 26;
  } else {
    target_letter = random(26);
  }
  selected_dots = 0;
  showing_result = false;
  question_ready = false;
  show_screen();
  repeat_letter();
}

void repeat_letter() {
  bool previous_failure = audio_failed;
  play_sound(target_letter + 1);
  if (!showing_result) {
    question_ready = !audio_failed || mode == learning;
    // Repeating restarts the timer after playback has finished.
    answer_started_at = millis();
  }
  if (previous_failure != audio_failed) show_screen();
}

void send_result() {
  if (!showing_result) {
    bluetooth_print("\r\nNo result yet.\r\n");
    return;
  }
  if (answer_correct) bluetooth_print("\r\nCorrect: ");
  else bluetooth_print("\r\nIncorrect: ");
  bluetooth_tx('A' + target_letter);
  bluetooth_print("; time_ms=");
  bluetooth_number(answer_time_ms);
  bluetooth_print("\r\n");
}

void check_answer() {
  if (!question_ready) return;
  answer_time_ms = millis() - answer_started_at;
  answer_correct = selected_dots == letter_mask(target_letter);
  showing_result = true;
  question_ready = false;
  if (mode == testing) send_result();
  else if (answer_correct) learned_letters |= 1UL << target_letter;
  audio_failed = false;
  show_screen();
  if (answer_correct) play_sound(30);
  else play_sound(31);
  feedback_started_at = millis();
  if (audio_failed) show_screen();
}

void setup() {
  bluetooth_init();
  setup_buttons();
  setup_display();
  setup_audio();
  randomSeed(analogRead(A3)); // Leave A3 unconnected.
  show_menu();
}

void write_character(bool space) {
  if (sentence_length == sizeof(sentence) - 1) return;
  char character = ' ';
  if (!space) {
    byte index = 0;
    while (index < 26 && letter_mask(index) != selected_dots) index++;
    if (index == 26) {
      invalid_input = true;
      show_screen();
      return;
    }
    character = 'A' + index;
    selected_dots = 0;
  }
  invalid_input = false;
  sentence[sentence_length++] = character;
  sentence[sentence_length] = '\0';
  show_screen();
}

void loop() {
  int button = read_button();
  if (button == hold_event) {
    change_mode();
  } else if (in_menu) {
    if (button == repeat_button) {
      mode = Mode((mode + 1) % mode_count);
      show_menu();
    }
  } else if (mode == learning && showing_result) {
    if (millis() - feedback_started_at >= 900) {
      if (answer_correct) start_exercise();
      else {
        selected_dots = 0;
        showing_result = false;
        show_screen();
        repeat_letter();
      }
    }
  } else if (button == repeat_button) {
    if (mode == writing) write_character(false);
    else repeat_letter();
  } else if (button == confirm_button) {
    if (mode == writing) write_character(true);
    else if (showing_result) start_exercise();
    else check_answer();
  } else if (button >= 0 && button < 6 && (question_ready ||
             (mode == writing && sentence_length < sizeof(sentence) - 1))) {
    selected_dots ^= 1U << button;
    invalid_input = false;
    show_screen();
  }

  char command;
  if (bluetooth_rx(command) && !in_menu) {
    if (command == 'r' && mode != writing) repeat_letter();
    if (command == '?') {
      if (mode == testing) send_result();
      else show_screen();
    }
  }
}
