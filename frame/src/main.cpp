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
#include "esp_http_client.h"

TFT_eSPI tft = TFT_eSPI();
SPIClass sdSPI = SPIClass(VSPI);
bool running = false;

using namespace std;
int loops = 0;
vector<string> imgs;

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

vector<string> findCurRotation() {
    vector<string> rot = {};
    esp_http_client_config_t config = {};
    config.url = "http://viktor498.mikrus.xyz:20498/p";
    esp_http_client_handle_t client = esp_http_client_init(&config);

    esp_http_client_open(client, 0);
    esp_http_client_fetch_headers(client);
    char buf[256];
    int len = 0;
    string text;

    while ((len = esp_http_client_read(client, buf, sizeof(buf))) > 0) {
        text.append(buf, len);
    }

    esp_http_client_close(client);
    esp_http_client_cleanup(client);

    string b = "/";
    for (auto& l : text) {
        if (l == '\n' || l == '\r') continue;
        if (l != ' ') {
            b += l;
        } else {
            rot.push_back(b);
            b = "/";
        }
    }
    if (b.size() > 1) rot.push_back(b);

    return rot;
}

void dwnImage(string imgName) {
    esp_http_client_config_t config = {};
    std::string fullUrl = "http://viktor498.mikrus.xyz:20498/files" + imgName;
    config.url = fullUrl.c_str();
    esp_http_client_handle_t client = esp_http_client_init(&config);

    esp_http_client_open(client, 0);
    int64_t clen = esp_http_client_fetch_headers(client);

    File file = SD.open(imgName.c_str(), FILE_WRITE);

    if (esp_http_client_get_status_code(client) == 200 && clen > 0)  {
        uint8_t buffer[1024];
        int64_t totalRead = 0;
        while (totalRead != clen) {
            int64_t chunkSize = esp_http_client_read(client, (char*)buffer, sizeof(buffer));
            if (chunkSize > 0) {
                totalRead += chunkSize;
                file.write(buffer, chunkSize);
            } else break;
        }
    }

    esp_http_client_close(client);
    esp_http_client_cleanup(client);
    file.close();
}

vector<string> fetchImages(bool display = false) {
    vector<string> newImgs = {};

    File root = SD.open("/");
    File entry = root.openNextFile();
    while (entry) {
        if(!entry.isDirectory()) {
            newImgs.push_back(entry.path());
            if (display) tft.println(entry.path());
        }
        entry.close();
        entry = root.openNextFile();
    }

    root.close();

    return newImgs;
}

void updateSdRot() {
    vector<string> sdImgs = fetchImages();
    vector<string> svImgs = findCurRotation();
    vector<string> toDel = {};
    vector<string> toDwn = {};

    for (auto& i : sdImgs) {
        bool hasImg = false;
        for (auto& j : svImgs) {
            if (j == i) hasImg = true;
        }
        if (!hasImg) toDel.push_back(i);
    }

    for (auto& i : svImgs) {
        bool hasImg = false;
        for (auto& j : sdImgs) {
            if (j == i) hasImg = true;
        }
        if (!hasImg) toDwn.push_back(i);
    }

    for (auto& i : toDel) {
        SD.remove(i.c_str());
    }

    for (auto& i : toDwn) {
        dwnImage(i);
    }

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

    tft.println("Image loading finished\n");
    for (int i = 0; i < 3; i++) {
        tft.println(("Starting in " + to_string(3 - i) + "s").c_str());
        delay(1000);
    }
    running = true;
    imgs = fetchImages(true);
}

void loop() {
    while (!running) delay(1);
    if (loops > 2) {
        updateSdRot();
        vector<string> newImgs = fetchImages();
        imgs.swap(newImgs);
        loops = 0;
    }
    for (auto& it : imgs) {
        ArduinoOTA.handle();
        delay(1000);

        TJpgDec.drawSdJpg(0, 0, it.c_str());
    }
    loops++;
}

// user -> telegram bot
// bot -> server
// server -> esp32 (done)
// esp32 -> sd card (done)
// sd -> esp32 (done)
// esp32 -> display (done)
