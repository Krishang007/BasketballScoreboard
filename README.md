# Basketball Scoreboard

A hands-on basketball scoreboard project built with an ESP32 and a small OLED display. Keep score for two teams, run a game clock, and hear a buzzer when time expires. The Wi-Fi edition also lets you choose the game length from a phone or laptop before tip-off.

This project is for pickup games, practice, and anyone who enjoys building practical electronics around basketball. It is also a compact embedded-systems project that demonstrates GPIO input, I²C display output, timing, and (in the Wi-Fi version) a local web interface.

## Two versions

| Sketch | What it does |
| --- | --- |
| [`bballHub/bballHub.ino`](bballHub/bballHub.ino) | Basic scoreboard. Starts with a 12-minute clock and uses the physical buttons for scoring and clock control. |
| [`bbalWfifi/bbalWfifi.ino`](bbalWfifi/bbalWfifi.ino) | Wi-Fi scoreboard. Hosts a setup page so you can set the game duration (1–48 minutes) before using the physical buttons during play. |

Both versions show Team A and Team B scores on a 128×64 OLED, count down the game clock, and sound a buzzer at zero. The Start button pauses/resumes the clock; when the clock has expired, pressing Start resets the game.

## Demo videos

See the scoreboard in action:

- [Demo 1](demo/scoreboard-demo-1.mp4)
- [Demo 2](demo/scoreboard-demo-2.mp4)

The video files are included in the [`demo/`](demo/) folder. On GitHub, open a video link to play it in the browser.

## Hardware

- ESP32 development board
- 128×64 I²C OLED using an SSD1306 controller (default I²C address `0x3C`)
- Three momentary push buttons
- Buzzer
- Jumper wires and a breadboard or a suitable enclosure

### Pin connections

| Part | ESP32 pin | Notes |
| --- | --- | --- |
| OLED SDA | GPIO 21 | I²C data |
| OLED SCL | GPIO 22 | I²C clock |
| Start/pause button | GPIO 13 | Other button terminal to GND |
| Team A score button | GPIO 12 | Other button terminal to GND |
| Team B score button | GPIO 14 | Other button terminal to GND |
| Buzzer signal | GPIO 27 | Connect ground to GND; check buzzer voltage/current requirements |

The buttons use the ESP32's internal pull-up resistors (`INPUT_PULLUP`), so each button reads as pressed when its pin is connected to ground. Connect the OLED and buzzer power according to the modules' voltage requirements, and share ground with the ESP32.

## Build and run

1. Open the sketch you want in the Arduino IDE (`bballHub.ino` or `bbalWfifi.ino`).
2. Select an ESP32 board and its serial port in the Arduino IDE.
3. Install the **Adafruit GFX Library** and **Adafruit SSD1306** library through Library Manager. `Wire`, `WiFi`, and `WebServer` are provided by the ESP32 Arduino core.
4. Confirm the pin connections and OLED I²C address match your hardware, then compile and upload.

### Using the basic version

The clock starts at 12:00. Press Start to run or pause it, and press either team button to add one point.

### Using the Wi-Fi version

After boot, the OLED shows the access point name and address. Connect a phone or laptop to the `BasketballHub` Wi-Fi network (password: `basketball`), then visit [http://192.168.4.1](http://192.168.4.1). Choose a duration from 1 to 48 minutes and submit it. Use the Start and team buttons on the scoreboard to control the game.

## Repository layout

```text
.
├── bballHub/
│   └── bballHub.ino       # Basic 12-minute scoreboard
└── bbalWfifi/
    └── bbalWfifi.ino     # Wi-Fi setup and configurable game clock
└── demo/
    ├── scoreboard-demo-1.mp4
    └── scoreboard-demo-2.mp4
```

## Current scope

This is an early, two-team scoreboard prototype. Each team button adds one point; the current controls do not include two- or three-point scoring, fouls, periods, or a shot clock. The Wi-Fi page configures the game duration before play; in-game scoring and clock control remain on the physical buttons.

## Ideas for future versions

- Add a compact enclosure and a more legible, court-side display
- Add configurable team names and period controls
- Add support for two- and three-point scoring
- Improve input handling for quick successive button presses
- Make Wi-Fi credentials configurable instead of using sketch defaults

## License

No license has been added yet. Add a license file if you want others to reuse, modify, or distribute this project under explicit terms.
