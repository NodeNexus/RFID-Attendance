# RFID attendance

Tap a card to sign in, tap again to sign out. Your computer keeps the list.

**[Try it in your browser](https://nodenexus.github.io/RFID-Attendance/)**

[![RFID attendance, shown in its browser demo](https://nodenexus.github.io/RFID-Attendance/preview.png)](https://nodenexus.github.io/RFID-Attendance/)

## What it does

- Signs people in and out by card and shows their name.
- Counts how many are signed in.
- Ignores the same card for five seconds, so one tap is one entry.
- Prints every scan as a CSV row, which the included script saves with date and time.
- Shows the number of an unknown card, ready to add.

## Parts

- Arduino Uno
- MFRC522 card reader and cards
- 16×2 LCD with I²C adapter

## Wiring

| Part | Pin | Board |
|---|---|---|
| MFRC522 | SDA (SS) | D10 |
| MFRC522 | RST | D9 |
| MFRC522 | MOSI | D11 |
| MFRC522 | MISO | D12 |
| MFRC522 | SCK | D13 |
| LCD | SDA | A4 |
| LCD | SCL | A5 |

The reader takes 3.3 V, never 5 V. A level shifter on its signal wires is the safe way to connect it to an Uno. The display takes 5 V.

## Build it

1. Open `RFID-Attendance.ino` in the Arduino IDE, choose the board **Arduino Uno** and upload.
2. Tap a card, copy the number on the display into `PEOPLE` with a name, and upload again.
3. If the screen stays blank, change its address in the sketch from `0x27` to `0x3F`.

Libraries, from the Arduino Library Manager: MFRC522 1.4.12, LiquidCrystal I2C 1.1.2.

## Using it

To keep the list, close the Serial Monitor and run this on the computer the board is plugged into. Use your own port in place of `COM5`:

```bash
pip install pyserial
python tools/serial_to_csv.py COM5 attendance.csv
```

The columns are `time`, `uptime_s`, `uid`, `name` and `event` (`in`, `out` or `unknown`).

## Settings

At the top of `RFID-Attendance.ino`:

| Setting | Default | What it does |
|---|---|---|
| `REPEAT_MS` | 5000 | The same card is ignored for this long. |

## Tested

The sketch compiles for the **Arduino Uno** (arduino:avr 1.8.8), and GitHub compiles it again on every push. The code was rewritten in December 2026 and has not run on a real board since. Check the wiring and try it without a load first.

## Good to know

- Who is signed in is forgotten when the board restarts. The saved list is not.
- Card numbers can be copied, so this suits a club or a workshop better than payroll.

## Licence

[MIT](LICENSE)
