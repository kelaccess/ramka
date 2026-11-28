# Ramka na lodówkę

Cel: Janek wysyła zdjęcie na Telegramie, a po chwili pokazuje się ono na ramce u cioci i wujka.

## Płytka

CYD (ESP32-2432S028R, „Cheap Yellow Display”): ESP32 z ekranem 2,8 cala 320×240 i dotykiem.

| Co | Szczegóły |
|---|---|
| Procesor | ESP32-WROOM-32, 4 MB flash, **bez PSRAM** (ok. 180 KB wolnej pamięci RAM) |
| Ekran | ILI9341, piny ustawione w `platformio.ini` (nie zmieniać) |
| Dotyk | XPT2046 na osobnym SPI: `SPI.begin(25, 39, 32, 33)`, CS = 33, IRQ = 36 |
| Dioda RGB | piny 4, 16, 17, świeci przy LOW |
| Czujnik światła | pin 34 (można ściemniać ekran w nocy) |
| Głośnik | pin 26, złącze JST |
| Złącze CN1 | I²C: SCL = 22, SDA = 27 |
| USB | dwa gniazda, podłączaj tylko jedno naraz |

Wbudowane czcionki nie mają polskich znaków: pisz „zolw”, nie „żółw”.

## Co jest teraz wgrane

Program startowy z `src/main.cpp`: łączy się z domowym WiFi, pokazuje adres IP i pozwala wgrać nowy program przez WiFi.

- W domu ramka ma adres `192.168.1.155` i nazwę `ramka`.
- Hasło do WiFi i hasło OTA są w `secrets.ini`. Ten plik nie może trafić do gita ani do internetu.

## Wgrywanie programu

Potrzebujesz VS Code z rozszerzeniem PlatformIO.

- **Przez WiFi (normalnie):** `pio run -e ota -t upload`
- **Kablem (pierwszy raz albo gdy WiFi nie działa):** `pio run -e usb -t upload`. Sprawdź w Menedżerze urządzeń numer portu COM (CH340) i wpisz go w `platformio.ini`.

**Każdy Twój program musi zachować blok „OTA - NIE USUWAC”.** Bez niego ramkę u cioci da się zaktualizować tylko kablem.

Jeśli wgrywanie przez WiFi wisi na „Waiting for device”, zapora Windows blokuje port 55910. Zezwól na niego dla Pythona.

## Plan całości (proponowana architektura)

```
Janek --zdjęcie--> bot Telegram --> serwer (Mikrus) --JPEG 320x240--> ramka u cioci
```

1. **Bot**: załóż własnego bota przez @BotFather. Bot przyjmuje zdjęcia tylko od osób z listy (numery ID z Telegrama). Bez tej listy każdy, kto znajdzie bota, wyśle coś cioci na lodówkę.
2. **Serwer** (Python, Mikrus 1.0: Ubuntu 24.04, 384 MB RAM, bez Dockera). Wystarczy Python z `venv`, a dane trzymaj w SQLite lub w plikach. Nie instaluj MySQL ani Dockera, bo nie zmieszczą się w pamięci. HTTPS daje darmowy adres `*.wykr.es` od Mikrusa, więc program serwera może podawać zwykłe HTTP na jednym z przydzielonych portów. Serwer:
   - odbiera zdjęcie i bierze największą wersję,
   - przycina je do 320×240 i zapisuje jako zwykły JPEG (baseline, nie progressive),
   - trzyma kilkadziesiąt ostatnich zdjęć.

   Przycinanie musi robić serwer: płytka nie ma PSRAM, a dekoder JPEG na płytce umie tylko pomniejszać 2, 4 albo 8 razy.
3. **Adres dla ramki**: np. `/ramka/<tajny-token>/lista.json` i `/ramka/<tajny-token>/<numer>.jpg`. Każda ramka ma własny token.
4. **Ramka**:
   - co kilka minut pobiera listę i wyświetla zdjęcia po kolei (biblioteka `TJpg_Decoder`),
   - dotknięcie ekranu przełącza na następne zdjęcie.
5. **U cioci**:
   - WiFi cioci ramka dostaje przez `WiFiManager`: gdy nie zna sieci, wystawia własne WiFi, w które ciocia wpisuje hasło z telefonu,
   - aktualizacje: ramka sama sprawdza na serwerze, czy jest nowy program (HTTP OTA), bo OTA z domu nie sięgnie do sieci cioci.
