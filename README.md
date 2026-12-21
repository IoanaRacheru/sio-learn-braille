# Sistem interactiv pentru exersarea alfabetului Braille

Proiect realizat pentru disciplina SIO, folosind o placa
Arduino UNO cu microcontroler ATmega328P.

Dispozitivul reda vocal o litera, iar utilizatorul introduce
combinatia Braille prin selectarea punctelor cu ajutorul
butoanelor. La confirmare, programul verifica raspunsul si
ofera feedback audio si vizual.

## Varianta curenta: doar modul Test

Programul principal este in `app/src/main/main.ino`. Celelalte fisiere
`.ino` din acelasi folder sunt compilate impreuna de Arduino IDE.

- Redarea unei litere aleatoare, fara indicii pe ecran
- Afisarea punctelor selectate si a rezultatului
- Masurarea timpului de raspuns
- Feedback audio corect/incorect
- Trimiterea rezultatului si timpului prin Bluetooth, folosind registrele USART
- Repetarea literei cu butonul alb si confirmarea cu butonul rosu

Aceasta varianta nu foloseste EEPROM pentru progres. Rezultatul curent
ramane doar in RAM si se pierde la repornire. Invatarea si scrierea libera
nu sunt active in programul principal. Backup-ul complet anterior a fost pastrat.

## Componente
- Arduino UNO cu ATmega328P
- Doua module cu cate patru butoane (sau modul cu 8 butoane, pe 2 coloane)
- Display OLED SSD1306 0.96 inch I2C
- Modul audio DFPlayer Mini
- Modul Bluetooth
- Difuzor si card microSD

Sase butoane reprezinta punctele Braille, iar celelalte doua
sunt folosite pentru Confirmare si Repetare.

