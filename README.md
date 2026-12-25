# Broadcast++ 1.0.1

Identyfikacja rozgłośni krótkofalowych i strojenie AM w SDR++ dla Windows x64. Osobny moduł, który może działać obok Priyoma i Essential++. Pobiera [publiczne plany HFCC](https://new.hfcc.org/data/) bez konta i klucza API.

## Zmiana w 1.0.1

Gdy kursor znajduje się nad oknem Broadcast++, zielony marker i dymek Essential++ są ukryte. Po powrocie na wodospad podgląd znów działa.

## Instalacja

1. Zamknij SDR++ i rozpakuj [najnowszą paczkę](https://github.com/TheMisterEQ/Broadcast-/releases/latest).
2. Umieść `broadcast_plus_plus.dll` w katalogu `modules` obok pozostałych modułów. Uruchom SDR++.
3. Wybierz aktywny odbiornik Radio i otwórz **Broadcast++** z lewego menu lub klawiszem **B**. Jeśli instalacja wymaga ręcznego ładowania modułów, dodaj Broadcast++ w Module Manager.
4. W **Ustaw QTH** podaj szerokość i długość geograficzną w stopniach dziesiętnych. N i E są dodatnie. Do czasu wpisania pozycji kolumna km pokazuje kreskę. Pozycja pozostaje w lokalnym pliku `broadcast.ini`.

## Nasłuch

- **VFO** śledzi częstotliwość aktywnego odbiornika. Kliknij sygnał na wodospadzie. Widok pokazuje wszystkie trwające według planu emisje w granicach ±2,5 kHz. W bocznym panelu widać do czterech kandydatów.
- **Teraz** pokazuje wszystkie aktualne emisje. **24 h** dodaje nadchodzące, uporządkowane według czasu rozpoczęcia. Znak +1 oznacza start jutro.
- **Po polsku** ogranicza listę do wpisów z kodem Pol. Przykład dla sezonu B26 — wybierz Teraz i Po polsku między 20 a 21 UTC. Sprawdź 6020 i 7305 kHz.
- Wyszukiwarka przyjmuje fragment nazwy, kod rozgłośni, język, kraj nadajnika, nazwę obiektu lub kHz. HFCC podaje nazwy głównie po angielsku. Najedź na ucięte pole, by zobaczyć pełny tekst.
- Kliknięcie **kHz** ustawia częstotliwość i AM. **Auto** uzbraja jedną przyszłą emisję na 10 sekund przed początkiem. Kolejny wybór zastępuje poprzedni. Działa też przy zamkniętym oknie do wyłączenia modułu lub programu. Odbiornik musi być uruchomiony. Wpisy cyfrowe nie uruchamiają strojenia AM.
- **UTC / LOCAL** przełącza zegar i godziny. Czas lokalny używa bieżącego przesunięcia systemu. W dniu zmiany czasu dla przyszłych emisji sprawdź UTC.

## Dane i ograniczenia

HFCC podaje plany nadawców. Lista nie identyfikuje sygnału na podstawie dźwięku. Niektóre stacje mogą nie zgłaszać emisji lub zmieniać program. Moc w kW jest deklarowana, a odległość w km to przybliżony dystans po powierzchni Ziemi do wskazanego nadajnika.

Przy starcie program czyta lokalny plik `broadcast_hfcc.zip`, następnie pobiera przez HTTPS harmonogram bieżącego sezonu z new.hfcc.org lub hfcc.org. Odświeża go codziennie i na żądanie. Po błędzie pozostawia poprzednie poprawne dane i ponawia próbę po godzinie. Bez internetu można zapisać archiwum sezonu (np. b26allx2.zip) pod nazwą `broadcast_hfcc.zip` obok `sdrpp.exe` i ponownie uruchomić SDR++. Zapis plików wymaga prawa zapisu do katalogu aplikacji.

## Kompatybilność i kompilacja

SDR++ 1.3.2 Windows x64, ImGui 1.87. Moduł weryfikuje konkretne kompilacje sdrpp_core.dll zgodne z Priyomem 2.5.5, m.in. nightly z 7 i 18 listopada 2026. Przy innym ABI interfejs nie zostanie zarejestrowany. Integracja wymaga sprawdzenia na działającym odbiorniku.

Budowanie z LLVM clang, lld-link i Pythonem 3 — `python build.py`. Alternatywnie ustaw zmienną ZIG na ścieżkę do Zig 0.13.0. Wynik to `build/broadcast_plus_plus.dll`.

Testy na Linuksie po kompilacji — `python3 fixture.py && g++ -std=c++17 test.cpp -o build/test && build/test build/sample.zip b26`. Aby sprawdzić pełny plan, uruchom `build/test b26allx2.zip b26`.

Most SDR++ na podstawie [Priyom 2.5.5](https://github.com/TheMisterEQ/SDRPlusPlus-Priyom.org) (MIT). Rozpakowywanie przez miniz 3.0.2 (licencja w vendor/LICENSE), dostosowany do kompilacji bez biblioteki standardowej. Projekt niezależny od HFCC i SDR++.
