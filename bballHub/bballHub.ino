//libraries used for basketball scoreboard
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>


#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

#define BTN_START  13
#define BTN_A      12
#define BTN_B      14
#define BUZZER_PIN 27
//variables to hold the scores and time
int teamAScore = 0;
int teamBScore = 0;
int minutes = 12;
int seconds = 0;

bool timerRunning = false;
unsigned long lastTick = 0;
unsigned long lastButtonPress = 0;
const int debounceDelay = 200;

void soundBuzzer() {
  digitalWrite(BUZZER_PIN, HIGH);
  delay(500);
  digitalWrite(BUZZER_PIN, LOW);
}

void resetGame() {
  teamAScore = 0;
  teamBScore = 0;
  minutes = 12;
  seconds = 0;
  timerRunning = false;
}

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);

  pinMode(BTN_START, INPUT_PULLUP);
  pinMode(BTN_A,     INPUT_PULLUP);
  pinMode(BTN_B,     INPUT_PULLUP);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED failed");
    for(;;);
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
}

void handleInput() {
  if (millis() - lastButtonPress < debounceDelay) return;

  if (digitalRead(BTN_START) == LOW) {
    if (minutes == 0 && seconds == 0) {
      resetGame();
    } else {
      timerRunning = !timerRunning;
      lastTick = millis();
    }
    lastButtonPress = millis();
  }

  if (digitalRead(BTN_A) == LOW) {
    teamAScore++;
    lastButtonPress = millis();
  }

  if (digitalRead(BTN_B) == LOW) {
    teamBScore++;
    lastButtonPress = millis();
  }
}

void updateTimer() {
  if (!timerRunning) return;

  if (millis() - lastTick >= 1000) {
    lastTick += 1000;

    if (seconds == 0) {
      if (minutes > 0) {
        minutes--;
        seconds = 59;
      } else {
        timerRunning = false;
        soundBuzzer();
      }
    } else {
      seconds--;
    }
  }
}

void renderDisplay() {
  display.clearDisplay();

  // game clock top center
  display.setTextSize(2);
  display.setCursor(35, 0);
  if (minutes < 10) display.print("0");
  display.print(minutes);
  display.print(":");
  if (seconds < 10) display.print("0");
  display.print(seconds);

  // team labels
  display.setTextSize(1);
  display.setCursor(0, 25);
  display.print("TEAM A");
  display.setCursor(80, 25);
  display.print("TEAM B");

  // scores
  display.setTextSize(3);
  display.setCursor(0, 40);
  display.print(teamAScore);
  display.setCursor(80, 40);
  display.print(teamBScore);

  display.display();
}

void loop() {
  handleInput();
  updateTimer();
  renderDisplay();
}