//libraries used 
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <WebServer.h>
#include <WiFi.h>

WebServer server(80);// Create a web server on port 80

// WiFi credentials
const char* ssid = "BasketballHub";
const char* password = "basketball";

// OLED display configuration
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

#define BTN_START  13
#define BTN_A      12
#define BTN_B      14
#define BUZZER_PIN 27

// Button and buzzer configuration
int teamAScore = 0;
int teamBScore = 0;
int minutes = 0;
int seconds = 0;
int setMinutes = 12;

bool timerRunning = false;
unsigned long lastTick = 0;
unsigned long lastButtonPress = 0;
const int debounceDelay = 200;
// Function to sound the buzzer for 500 milliseconds
void soundBuzzer() {
  digitalWrite(BUZZER_PIN, HIGH);
  delay(500);
  digitalWrite(BUZZER_PIN, LOW);
}
// Function to reset the game state
void resetGame() {
  teamAScore = 0;
  teamBScore = 0;
  minutes = setMinutes;
  seconds = 0;
  timerRunning = false;
}
// Function to start the WiFi access point and set up the web server
void startWiFi() {
  WiFi.softAP(ssid, password);

  server.on("/", []() {
    String html = R"(
      <html>
      <head>
        <meta charset='UTF-8'>
        <meta name='viewport' content='width=device-width, initial-scale=1'>
        <style>
          * { box-sizing: border-box; margin: 0; padding: 0; }
          body { font-family: sans-serif; background: #111; color: white; display: flex; flex-direction: column; align-items: center; justify-content: center; min-height: 100vh; padding: 20px; }
          .card { background: #1a1a1a; border-radius: 16px; padding: 32px 24px; width: 100%; max-width: 340px; text-align: center; border: 1px solid #333; }
          .title { font-size: 1.6em; font-weight: bold; color: #ff6600; margin-bottom: 6px; }
          .subtitle { font-size: 0.9em; color: #888; margin-bottom: 28px; }
          label { font-size: 0.85em; color: #aaa; display: block; margin-bottom: 8px; }
          input { font-size: 2em; width: 100px; text-align: center; padding: 10px; border-radius: 10px; border: 2px solid #333; background: #222; color: white; margin-bottom: 24px; }
          input:focus { outline: none; border-color: #ff6600; }
          button { width: 100%; font-size: 1.1em; padding: 16px; background: #ff6600; color: white; border: none; border-radius: 12px; font-weight: bold; letter-spacing: 0.05em; }
          button:active { background: #cc5200; }
        </style>
      </head>
      <body>
        <div class='card'>
          <div class='title'>BASKETBALL HUB</div>
          <div class='subtitle'>Set game time before starting</div>
          <form action='/settime'>
            <label>MINUTES</label>
            <input type='number' name='min' min='1' max='48' value='12'><br>
            <button type='submit'>START GAME</button>
          </form>
        </div>
      </body>
      </html>
    )";
    server.send(200, "text/html", html);
  });

  server.on("/settime", []() {
    if (server.hasArg("min")) {
      setMinutes = server.arg("min").toInt();
      minutes = setMinutes;
      seconds = 0;
      timerRunning = false;
      teamAScore = 0;
      teamBScore = 0;

      String html = R"(
        <html>
        <head>
          <meta charset='UTF-8'>
          <meta name='viewport' content='width=device-width, initial-scale=1'>
          <style>
            * { box-sizing: border-box; margin: 0; padding: 0; }
            body { font-family: sans-serif; background: #111; color: white; display: flex; flex-direction: column; align-items: center; justify-content: center; min-height: 100vh; padding: 20px; }
            .card { background: #1a1a1a; border-radius: 16px; padding: 32px 24px; width: 100%; max-width: 340px; text-align: center; border: 1px solid #333; }
            .check { font-size: 2.5em; color: #00cc66; margin-bottom: 12px; }
            .title { font-size: 1.4em; font-weight: bold; color: white; margin-bottom: 8px; }
            .sub { font-size: 0.95em; color: #aaa; margin-bottom: 6px; }
            .time { font-size: 2em; font-weight: bold; color: #ff6600; margin: 12px 0 20px; }
            .hint { font-size: 0.85em; color: #666; margin-bottom: 24px; }
            a button { width: 100%; font-size: 1em; padding: 14px; background: #222; color: #ff6600; border: 1px solid #ff6600; border-radius: 12px; font-weight: bold; }
          </style>
        </head>
        <body>
          <div class='card'>
            <div class='check'>OK</div>
            <div class='title'>Time Set!</div>
            <div class='sub'>Game duration</div>
            <div class='time'>)" + String(setMinutes) + R"( min</div>
            <div class='hint'>Press START button on hub to begin</div>
            <a href='/'><button>Change Time</button></a>
          </div>
        </body>
        </html>
      )";
      server.send(200, "text/html", html);
    }
  });

  server.begin();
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

  display.setTextSize(2);
  display.setCursor(35, 0);
  if (minutes < 10) display.print("0");
  display.print(minutes);
  display.print(":");
  if (seconds < 10) display.print("0");
  display.print(seconds);

  display.setTextSize(1);
  display.setCursor(0, 25);
  display.print("TEAM A");
  display.setCursor(80, 25);
  display.print("TEAM B");

  display.setTextSize(3);
  display.setCursor(0, 40);
  display.print(teamAScore);
  display.setCursor(80, 40);
  display.print(teamBScore);

  display.display();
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
  display.setTextColor(SSD1306_WHITE);

  startWiFi();

  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(5, 10);
  display.print("Connect to WiFi:");
  display.setCursor(5, 25);
  display.print("BasketballHub");
  display.setCursor(5, 40);
  display.print("192.168.4.1");
  display.display();

  minutes = 0;
  while (minutes == 0) {
    server.handleClient();
  }
}

void loop() {
  server.handleClient();
  handleInput();
  updateTimer();
  renderDisplay();
}