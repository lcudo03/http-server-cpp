# C++ HTTP Server

Prosty edukacyjny serwer HTTP napisany w C++ z użyciem socketów POSIX.

## Funkcje

- nasłuchiwanie na porcie `8080`,
- obsługa podstawowego żądania `GET`,
- proste routingi:
  - `/`
  - `/status`
  - `/api/message`
- odpowiedzi HTML i JSON,
- obsługa błędów `404 Not Found`,
- obsługa błędów `405 Method Not Allowed`,
- budowanie przez CMake.

## Wymagania

Projekt działa na systemach obsługujących sockety POSIX, np.:

- Linux,
- macOS,
- WSL na Windowsie.

Wymagane narzędzia:

```bash
cmake
g++
```

Albo inny kompilator C++ zgodny z C++17.

## Budowanie projektu

Utwórz katalog build:

```bash
mkdir build
cd build
```

Wygeneruj pliki budowania:

```bash
cmake ..
```

Zbuduj projekt:

```bash
cmake --build .
```

## Uruchomienie

Będąc w katalogu `build`, uruchom:

```bash
./cpp-http-server
```

Po uruchomieniu wejdź w przeglądarce na:

```text
http://localhost:8080
```

## Dostępne endpointy

### Strona główna

```text
GET /
```

Zwraca prostą stronę HTML.

### Status serwera

```text
GET /status
```

Przykładowa odpowiedź:

```json
{
  "status": "ok",
  "server": "cpp-http-server"
}
```

### Przykładowe API

```text
GET /api/message
```

Przykładowa odpowiedź:

```json
{
  "message": "Hello from C++ HTTP server"
}
```

## Testowanie przez curl

```bash
curl http://localhost:8080/
curl http://localhost:8080/status
curl http://localhost:8080/api/message
```

## Czyszczenie projektu

Najprościej usuń katalog `build`:

```bash
rm -rf build
```

## Struktura projektu

```text
cpp-http-server/
├── CMakeLists.txt
├── README.md
├── .gitignore
└── src/
    └── main.cpp
```

## Uwaga

To jest projekt edukacyjny. Nie powinien być używany jako produkcyjny serwer HTTP bez dodania m.in.:

- obsługi wielu klientów jednocześnie,
- pełnego parsera HTTP,
- HTTPS,
- limitów bezpieczeństwa,
- lepszego logowania,
- obsługi plików statycznych,
- testów.
