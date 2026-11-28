# Serwer ramki (Mikrus 1.0 `viktor498`)

Instrukcja dla Janka i jego agenta AI. Stan sprawdzony 2026-11-26.

## Dostęp

| Co | Wartość |
|---|---|
| SSH | `ssh root@viktor498.mikrus.xyz -p 10498` |
| Hasło roota | od taty; nie wpisuj go do kodu, gita ani czatu z AI |
| SSH w przeglądarce | https://viktor498.mikrus.cc |
| Panel Mikrusa | https://mikr.us/panel/ (porty, reinstalacja, auto-deploy z GitHuba) |
| Dokumentacja | https://wiki.mikr.us/ |

## Co ma serwer

- Ubuntu 24.04, **384 MB RAM**, ok. 5 GB dysku, strefa czasowa UTC.
- Jest: Python 3.12, git, curl, nano, vim.
- Nie ma: `pip`, `python3-venv`, `sqlite3` (doinstaluj w kroku 2).
- **Nie ma Dockera i nie będzie** (plan 1.0 go nie obsługuje).

## Porty i adresy (sprawdzone testowym serwerem)

| Port | Z internetu | Do czego |
|---|---|---|
| 10498 | SSH (przekierowany na 22) | logowanie |
| **20498** | `https://viktor498-20498.wykr.es` | **aplikacja ramki** |
| 30498 | `http://viktor498.mikrus.xyz:30498` | zapas (np. wersja testowa) |

- Aplikacja na porcie 20498 podaje **zwykłe HTTP**. HTTPS robi Mikrus po swojej stronie, więc nie instaluj certbota ani nginx.
- Nasłuchuj na `::` (IPv4 i IPv6 naraz), np. `uvicorn ... --host :: --port 20498`.
- Adres IPv6 serwera: `2a01:4f9:2b:27a9::498`. Przez IPv6 widać z internetu wszystkie porty, także 22.

## Pierwsze kroki (po kolei)

1. **Klucz SSH zamiast hasła.**
   - Na swoim komputerze: `ssh-keygen -t ed25519`.
   - Zawartość pliku `.pub` dopisz na serwerze do `/root/.ssh/authorized_keys`.
   - Sprawdź logowanie kluczem w **drugim** oknie, nie zamykając pierwszego.
   - Dopiero potem zmień hasło roota (`passwd`) i podaj nowe tacie.
2. **Pakiety:** `apt update && apt upgrade -y && apt install -y python3-venv python3-pip sqlite3`
3. **Czas polski:** `timedatectl set-timezone Europe/Warsaw`
4. **Aplikacja w `/opt/ramka`:**
   - kod z gita (`git clone` z prywatnego repo na GitHubie),
   - środowisko Pythona w `/opt/ramka/.venv`,
   - sekrety w `/opt/ramka/.env` z `chmod 600`, plik w `.gitignore`.
5. **Usługa systemd** `ramka.service`:
   - z `Restart=always`, żeby aplikacja wstawała po restarcie serwera,
   - logi czytasz przez `journalctl -u ramka -f`.
6. **Wdrażanie:**
   - na komputerze: zmiana, potem `git push`,
   - na serwerze: `cd /opt/ramka && git pull && systemctl restart ramka`.

   Później możesz włączyć auto-deploy z GitHuba w panelu Mikrusa.

## Zasady twarde

1. **Nigdy nie skanuj sieci** (nmap, skanery portów, „testy włamań”). Mikrus blokuje za to serwer bez ostrzeżenia. Dotyczy też poleceń, które zaproponuje agent AI.
2. **Pamięć 384 MB.** Na serwerze działa jeden proces Pythona. Bez Dockera, bez MySQL/PostgreSQL (wystarczy SQLite) i bez budowania projektów Node.js. Agent AI (np. Claude Code) działa na Twoim komputerze, nie na serwerze.
3. **Kod zmieniasz tylko na komputerze i przez git.** Poprawka zrobiona `nano` na serwerze zniknie przy następnym `git pull` albo rozjedzie się z repo.
4. **Sekrety tylko w `.env`**: token bota, tokeny ramek. Nigdy w kodzie ani w gicie. Jeśli token wycieknie, od razu wygeneruj nowy (w @BotFather: `/revoke`).
5. **Zdjęcia trzymaj tylko w rozmiarze 320×240** (ok. 30 KB). 5 GB dysku mieści ponad 100 tys. takich zdjęć, więc nie trzeba pisać sprzątania.
6. **Kopia danych:** raz w miesiącu ściągnij `/opt/ramka/data` na swój komputer (`scp -P 10498 -r root@viktor498.mikrus.xyz:/opt/ramka/data .`). Kod ma kopię na GitHubie.

Architektura całej ramki (bot, API dla ramki, aktualizacje): `README.md`.
