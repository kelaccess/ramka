# Ramka na lodówkę - zasady dla AI

Opis projektu, płytki i architektury: `README.md`. Serwer (dostęp, porty, zasady): `SERWER.md`. Na starcie sesji przeczytaj też `STAN.md`.

Sposób pracy według `DEKALOG.md`:
- jedno małe zadanie naraz, przy większym najpierw plan,
- nowa funkcja na osobnej gałęzi,
- commit po każdym działającym kroku, a przed commitem pokaż Jankowi `git diff`,
- na koniec sesji zaktualizuj `STAN.md`,
- „gotowe” tylko z poleceniem, którym Janek sam to sprawdzi.

Zasady twarde:

1. **Blok OTA zostaje w każdej wersji programu** (`setupOta()` w `setup()` i `ArduinoOTA.handle()` w `loop()`). Gdy dojdzie HTTP OTA z serwera, ArduinoOTA zostaje obok jako droga awaryjna w domu.
2. **Nie zmieniaj `board_build.partitions = min_spiffs.csv`.** Tabeli partycji nie da się zmienić przez OTA, a OTA wymaga dwóch slotów na program.
3. **Nie zmieniaj pinów wyświetlacza w `platformio.ini`.** Są sprawdzone na tej płytce.
4. **Sekrety tylko w `secrets.ini`** (WiFi, hasło OTA, token ramki, token bota). Do kodu trafiają przez `build_flags`. Plik jest w `.gitignore` i nie idzie do gita ani do czatu.
5. **Pamięć:** płytka nie ma PSRAM. Duże bufory alokuj na stercie (`malloc`/`heap_caps_malloc`), nie jako tablice statyczne. JPEG pobieraj w rozmiarze 320×240, nie większym.
6. **Tekst na ekranie bez polskich znaków** (wbudowane czcionki ich nie mają).
7. Przed wgraniem: `pio run` musi przejść bez błędów.
