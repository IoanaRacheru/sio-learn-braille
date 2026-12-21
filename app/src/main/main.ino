#include <Wire.h>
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

bool oled_ready = false;
bool audio_failed = false;
byte selected_dots = 0;
byte target_letter = 0; // 0 = A, 1 = B, ..., 25 = Z.
bool question_ready = false;
bool showing_result = false;
bool answer_correct = false;
unsigned long answer_started_at = 0;
unsigned long answer_time_ms = 0;

void start_exercise() {
  target_letter = random(26);
  selected_dots = 0;
  send_selected_dots();
  showing_result = false;
  question_ready = false;
  show_screen();
  repeat_letter();
}

void repeat_letter() {
  play_sound(target_letter + 1);
  if (!showing_result) {
    question_ready = !audio_failed;
    // Repeating restarts the timer after playback has finished.
    answer_started_at = millis();
  }
  show_screen();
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
  send_result();
  show_screen();
  if (answer_correct) play_sound(30);
  else play_sound(31);
  show_screen();
}

void setup() {
  bluetooth_init();
  setup_buttons();
  setup_display();
  setup_audio();
  randomSeed(analogRead(A3)); // Leave A3 unconnected.
  bluetooth_print("Test ready. r = repeat, ? = last result.\r\n");
  show_screen();
  play_sound(28); // /mp3/0028.mp3: Mod testare.
  start_exercise();
}

void loop() {
  int button = read_button();
  if (button == repeat_button) {
    repeat_letter();
  } else if (button == confirm_button) {
    if (showing_result) start_exercise();
    else check_answer();
  } else if (button >= 0 && button < 6 && question_ready) {
    // Each press selects or deselects one Braille dot.
    selected_dots ^= 1U << button;
    send_selected_dots();
    show_screen();
  }

  char command;
  if (bluetooth_rx(command)) {
    if (command == 'r') repeat_letter();
    if (command == '?') send_result();
  }
}
