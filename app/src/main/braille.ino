// Dot numbers for A-Z, in alphabetical order.
const char alphabet_dots[26][6] = {
  "1", "12", "14", "145", "15", "124", "1245", "125", "24", "245",
  "13", "123", "134", "1345", "135", "1234", "12345", "1235",
  "234", "2345", "136", "1236", "2456", "1346", "13456", "1356"
};

byte letter_mask(byte letter_index) {
  byte mask = 0;
  for (byte index = 0; alphabet_dots[letter_index][index] != '\0'; index++) {
    char dot = alphabet_dots[letter_index][index];
    mask |= 1U << (dot - '1');
  }
  return mask;
}
