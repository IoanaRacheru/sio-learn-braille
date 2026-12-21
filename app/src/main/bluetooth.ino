void bluetooth_init() {
  // Oprim USART pentru configurare.
  UCSR0B = 0;

  // Viteza normala, U2X0 = 0.
  UCSR0A = 0;

  // Calculam setarea pentru 9600 baud, la 16 MHz.
  const unsigned int baud_setting = F_CPU / (16UL * 9600UL) - 1;
  UBRR0H = baud_setting >> 8;
  UBRR0L = baud_setting & 0xFF;

  // 8 biti de date, fara paritate, 1 bit de stop.
  UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);

  // Activam receptia si transmisia.
  UCSR0B = (1 << RXEN0) | (1 << TXEN0);
}

void bluetooth_tx(char character) {
  while ((UCSR0A & (1 << UDRE0)) == 0) {}
  UDR0 = character;
}

bool bluetooth_rx(char& character) {
  if ((UCSR0A & (1 << RXC0)) == 0) return false;

  byte status = UCSR0A;
  char received_character = UDR0;

  if (status & ((1 << FE0) | (1 << DOR0) | (1 << UPE0))) return false;

  character = received_character;
  return true;
}

void bluetooth_print(const char* text) {
  // Trimitem textul caracter cu caracter, pana la '\0'.
  for (int index = 0; text[index] != '\0'; index++) bluetooth_tx(text[index]);
}

void bluetooth_number(unsigned long number) {
  // Maximum 10 cifre si '\0'.
  char digits[11];

  // Transformam numarul in text zecimal si il trimitem.
  ultoa(number, digits, 10);
  bluetooth_print(digits);
}

void send_selected_dots() {
  // Trimitem selectia curenta, in ordinea punctelor 1-6.
  bluetooth_print("\r\nPuncte: ");
  if (selected_dots == 0) bluetooth_tx('-');
  for (byte dot = 0; dot < 6; dot++) {
    if (selected_dots & (1U << dot)) bluetooth_tx('1' + dot);
  }
  bluetooth_print("\r\n");
}
