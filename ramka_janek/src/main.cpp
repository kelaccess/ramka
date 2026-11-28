#include <Arduino.h>
#include <ArduinoOTA.h>
#include <TFT_eSPI.h>
#include <WiFi.h>
#include <TJpg_Decoder.h>
#include <SD.h>
#include <SPI.h>
#include <cstdint>
#include <vector>
#include <string>

TFT_eSPI tft = TFT_eSPI();
SPIClass sdSPI = SPIClass(VSPI);
bool running = false;

using namespace std;

vector<string> imgs;
int loops = 0;

const char* ramkaBanner[] = {
  " ____   ___   __  __  _  __   ___  ",
  "|  _ \\ / _ \\ |  \\/  || |/ /  / _ \\ ",
  "| |_) | |_| || |\\/| || ' /  | |_| |",
  "|  _ <|  _  || |  | || . \\  |  _  |",
  "|_| \\_\\_| |_||_|  |_||_|\\_\\ |_| |_|"
};

bool tft_output(int16_t x, int16_t y, uint16_t w, uint16_t h, uint16_t* bitmap) {
    if (y >= tft.height()) return 0;
    Serial.printf("Block x=%d y=%d w=%d h=%d\n", x, y, w, h);
    tft.pushImage(x, y, w, h, bitmap);
    yield(); // Feed the ESP32 watchdog timer between tiles
    return 1;
}

void fetchImages(bool display = false) {
    vector<string> newImgs = {};

    File root = SD.open("/");
    File entry = root.openNextFile();
    while (entry) {
        if(!entry.isDirectory()) {
            newImgs.push_back(entry.path());
             if (display) tft.println(entry.path());
        }
        entry = root.openNextFile();
    }
    imgs.swap(newImgs);
    loops = 0;
}

void setup() {
    Serial.begin(115200);
    tft.init();
    analogWrite(21, 100);
    tft.writecommand(0x26); tft.writedata(0x04);
    tft.invertDisplay(true);
    tft.setRotation(3);
    tft.fillScreen(TFT_BLACK);
    tft.setCursor(0, 0);
    tft.setTextColor(TFT_WHITE);
    tft.fillScreen(TFT_BLACK);

    sdSPI.begin(18, 19, 23, 5);

    bool sdMounted = false;
    for (int i = 0; i < 5; i++) {
        if (SD.begin(5, sdSPI, 4000000)) {
            sdMounted = true;
            break;
        }
        delay(200);
    }

    for (auto& line : ramkaBanner) {
        tft.println(line);
    }

    if (!sdMounted) {
        tft.println("\n mount failed");
        return;
    } else tft.println("\nSd mounted\n");

    TJpgDec.setJpgScale(1);
    TJpgDec.setSwapBytes(true);
    TJpgDec.setCallback(tft_output);

    WiFi.begin(WIFI_SSID, WIFI_PASS);
    while (WiFi.status() != WL_CONNECTED) delay(250);

    ArduinoOTA.setHostname("ramka");
    ArduinoOTA.setPassword(OTA_PASS);
    ArduinoOTA.begin();

    fetchImages(true);

    tft.println("Image loading finished\n");
    for (int i = 0; i < 3; i++) {
        tft.println(("Starting in " + to_string(3 - i) + "s").c_str());
        delay(1000);
    }
    running = true;

}

void loop() {
    while (!running) delay(1);
    if (loops > 2) fetchImages();
    for (auto& it : imgs) {
        ArduinoOTA.handle();
        delay(1000);

        TJpgDec.drawSdJpg(0, 0, it.c_str());
    }
    loops++;
}

// user -> telegram bot
// bot -> server
// server -> esp32
// esp32 -> sd card
// sd -> esp32 (done)
// esp32 -> display (done)
