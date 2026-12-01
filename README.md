# Symulator Schroniska dla Zwierząt (Tamagotchi C++)

Konsolowa gra symulacyjna typu Tamagotchi napisana w języku C++17 z wykorzystaniem paradygmatu programowania obiektowego (OOP) oraz interfejsu tekstowego TUI (kolory ANSI i grafika ASCII).

## Główne funkcjonalności
* **Opieka nad zwierzętami różnych gatunków:** Przyjmowanie do schroniska psów, kotów i koni, karmienie, zabawa, leczenie, zmiana imion oraz oddawanie podopiecznych do adopcji.
* **Dynamiczny cykl życia:** Zwierzęta starzeją się każdego dnia (każdy gatunek ma inną maksymalną długość życia), mogą zachorować z głodu lub wyczerpania, a nieleczona przez 2 dni choroba prowadzi do śmierci.
* **Losowe zdarzenia:** Podczas zabawy z koniem w stajni istnieje 50% szansy, że losowy pies lub kot pobiegnie za opiekunem i otrzyma premię do szczęścia.
* **Zapis i odczyt stanu gry:** Serializacja obiektów umożliwiająca zapis postępów rozgrywki do pliku tekstowego oraz ich późniejsze wczytanie.

## Zastosowane mechanizmy programowania obiektowego (C++)
* **Abstrakcja i dziedziczenie:** Abstrakcyjna klasa bazowa `Zwierze` z metodami czysto wirtualnymi (`= 0`) oraz trzy klasy pochodne (`Pies`, `Kot`, `Kon`) nadpisujące zachowania słowem kluczowym `override`.
* **Polimorfizm i kompozycja:** Klasa `Schronisko` przechowuje podopiecznych w kontenerze `std::vector<std::unique_ptr<Zwierze>>`, wywołując polimorficznie m.in. `nakarm()`, `bawSie()`, `uplywDnia()`, `rysuj()` oraz `serializuj()`.
* **Enkapsulacja:** Prywatne pola klas chronione setterami pilnującymi poprawności przedziałów wartości (`0–100`) oraz gettery oznaczone jako `const`.
* **Przeciążanie operatorów:**
  * `operator==` – weryfikacja unikalności numeru ID (chipu) przy przyjmowaniu nowego zwierzęcia.
  * `operator<` – sortowanie listy podopiecznych według poziomu głodu przy użyciu `std::sort`.
  * `operator<<` – formatowanie i wyświetlanie pełnej karty statystyk zwierzęcia.
* **Obsługa wyjątków (`try-catch-throw`):** Bezpieczna walidacja błędnych operacji (np. próba adopcji chorego/martwego zwierzęcia, brak karmy w magazynie, duplikat ID, niepoprawny plik zapisu).

## Diagram klas UML
![Diagram klas UML](uml.drawio.png)

## Kompilacja i uruchomienie

Wymagany kompilator wspierający standard **C++17** (np. `g++`). W katalogu głównym projektu uruchom:

```bash
g++ -std=c++17 -Iinclude src/main.cpp src/Zwierze.cpp src/Pies.cpp src/Kot.cpp src/Kon.cpp src/Schronisko.cpp -o schronisko