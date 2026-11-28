# Dekalog: jak robić projekt, żeby nie skończył się spaghetti

Dziesięć nawyków. Nic tu nie jest na ocenę, ale każdy z nich oszczędza godziny szukania, co się zepsuło.

**1. Git od pierwszego dnia.**
Commit to punkt zapisu w grze. Zapisuj po każdym kroku, który działa, a w opisie pisz, co zmieniłeś.
`git add -A && git commit -m "ramka pokazuje pierwsze zdjecie"`

**2. Gałąź `main` zawsze działa.**
Nową rzecz robisz na osobnej gałęzi: `git switch -c dotyk`. Gdy działa, łączysz ją z `main`. Gdy nie wyszło, porzucasz gałąź, a `main` zostaje nietknięty.

**3. Sekrety nigdy nie trafiają do gita.**
Hasła i tokeny trzymasz w `secrets.ini` albo `.env`, a te pliki są w `.gitignore`. Jeśli token wycieknie, od razu generujesz nowy.

**4. Agentowi dawaj jedno małe zadanie naraz.**
Dobre zadanie: „dodaj przełączanie zdjęć dotknięciem ekranu”. Złe: „zrób całą ramkę”. Przy czymś większym najpierw każ mu napisać plan, przeczytaj go, dopiero potem niech robi.

**5. Czytaj, co zrobił agent.**
Przed commitem sprawdź zmiany: `git diff`. Jeśli czegoś nie rozumiesz, każ agentowi wytłumaczyć. Kod, którego nie rozumiesz, to pożyczka, którą kiedyś spłacisz.

**6. „Działa” znaczy „widziałem”.**
Działa, gdy zdjęcie pojawiło się na ekranie albo `curl` zwrócił to, co trzeba. To, że agent napisał „gotowe”, jeszcze nic nie znaczy. Każ mu podać polecenie, którym sam to sprawdzisz.

**7. Notatki dla przyszłego siebie.**
Prowadź trzy pliki:
- `README.md`: co to jest i jak to uruchomić,
- `CLAUDE.md`: zasady dla agenta,
- `STAN.md`: kilka linijek o tym, co działa i co dalej. Aktualizuj go na koniec każdego dnia pracy.

Agent czyta te pliki na starcie, więc nie musisz mu wszystkiego tłumaczyć od nowa.

**8. Kopie zapasowe w dwóch miejscach.**
Kod: komputer i GitHub (`git push` po każdej sesji). Dane z serwera: serwer i Twój dysk, ściągane raz w miesiącu.

**9. Ciocia to klient.**
Na ramkę u cioci trafia tylko wersja sprawdzona w domu. Oznacz ją tagiem (`git tag v1.0`), żeby w razie kłopotów wiedzieć, co tam działa, i móc do tego wrócić.

**10. Najprostsze rozwiązanie, które działa.**
Nie dodawaj bibliotek „na zapas”. Plik ma więcej niż ok. 300 linii albo funkcji nie da się opisać jednym zdaniem? Poproś agenta, żeby go podzielił.

**Gdy coś się zepsuło:** bez paniki.
- `git log` pokaże ostatnie punkty zapisu, a `git diff` to, co zmieniłeś od ostatniego commita.
- Najgorszy scenariusz to powrót do ostatniego działającego commita i strata najwyżej jednego wieczoru pracy.
