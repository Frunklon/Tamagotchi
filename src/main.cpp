#include <iostream>
#include <memory>
#include <limits>
#include <cstdlib>
#include <ctime>
#include "Schronisko.h"
#include "Pies.h"
#include "Kot.h"
#include "Kon.h"

using namespace std;

const string RESET ="\033[0m";
const string CZERWONY ="\033[31m";
const string ZIELONY ="\033[32m";
const string ZOLTY = "\033[33m";
const string CYJAN ="\033[36m";
const string POGRUB ="\033[1m";

int wczytajLiczbe(){ //funkcja pomocnicza do wczytywania liczb (chroni przed zawieszeniem przy wpisaniu liter)
    int x;
    while(!(cin >>x)){
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max() , '\n');
        cout << CZERWONY << "Błąd! Podaj poprawną liczbę: "  << RESET;

    }
    return x;
}

void pauza(){
    cout << endl << CYJAN << "Wciścnij enter aby kontynuowac..." << RESET;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}



int main(){
    system("chcp 65001 > nul");
    srand(static_cast<unsigned int>(time(nullptr)));

    Schronisko schronisko;

    try{
        schronisko.przyjmijZwierze(make_unique<Pies>(101, "Reksio", 3));
        schronisko.przyjmijZwierze(make_unique<Kot>(102, "Łatek", 7));
        schronisko.przyjmijZwierze(make_unique<Kon>(103,"Pegaz",35));

    } catch (const exception& e) {
        cout << CZERWONY << "Błąd inicjalizacji: " << e.what() << RESET << endl;
    }

    int wybor = -1;
    while (wybor != 0){
        system("cls");

        cout << CYJAN << POGRUB;
        cout << "====================================================================\n";
        cout << "                   SYMULATOR SCHRONISKA - TAMAGOTCHI C++            \n";
        cout << "====================================================================\n";
        cout << ZOLTY << "Dzien: " << schronisko.getDzien()
             << "  |  Zapasy karmy: " << schronisko.getZapasKarmy()
             << "  |  Odeszło za tęczowy most: " << schronisko.getLicznikZgonow() << RESET << endl;
        cout << CYJAN << "------------------------------------------------------------------\n" << RESET;    

        schronisko.wyswietlWszystkie();

        cout << CYJAN << "----------------------------------------------------------------------\n" << RESET;
        cout << ZIELONY << " 1." << RESET << " Przyjmij nowe zwierzę do schroniska \n";
        cout << ZIELONY << " 2." << RESET << " Nakarm zwierzę \n";
        cout << ZIELONY << " 3." << RESET << " Pobaw się ze zwierzeciem \n";
        cout << ZIELONY << " 4." << RESET << " Ulecz chore zwierze \n";
        cout << ZIELONY << " 5." << RESET << " Zmien imie zwierzecia \n";
        cout << ZIELONY << " 6." << RESET << " Oddaj zwierzę do adopcji \n";
        cout << ZIELONY << " 7." << RESET << " Sortuj zwierzecia według poziomu głodu \n";
        cout << ZOLTY << " 8." << RESET << " Zakończ dzień (Przejdź do następnego dnia ) \n";
        cout << CZERWONY << " 0." << RESET << " Wyjdź z gry \n";
        cout << CYJAN << " 9." << RESET << " Zapisz stan gry do pliku\n";
        cout << CYJAN << "10." << RESET << " Wczytaj stan gry z pliku\n";
        cout << CYJAN << "=======================================================================\n"<< RESET;
        cout << "Twój wybór: ";
        wybor = wczytajLiczbe();

        if( wybor == 0){
            cout << ZIELONY << "Dziekujemy za opiekę nad zwierzętami!! <3 Do zobaczenia!" << RESET;
            break;
        }


        try{
            if(wybor == 1){
                cout << "\nWybierz gatunek (1 - Pies,  2 - Kot,  3 - Koń): ";
                int gatunek = wczytajLiczbe();
                cout << "Podaj unikalny numer ID (chip): ";
                int id = wczytajLiczbe();
                cout << "Podaj imię zwierzaka: ";
                string imie;
                cin >> imie;

                if(gatunek == 1){
                    schronisko.przyjmijZwierze(make_unique<Pies>(id, imie));
                }
                else if(gatunek == 2){
                    schronisko.przyjmijZwierze(make_unique<Kot>(id, imie));
                }
                else if(gatunek == 3){
                    schronisko.przyjmijZwierze(make_unique<Kon>(id, imie));
                }
                else{
                    throw invalid_argument("Wybrano nieistniejący gatunek!");
                }
            }
            else if(wybor ==2){
                cout << "\n Podaj ID zwierzaka do nakarmienia: ";
                int id=wczytajLiczbe();
                cout << "Podaj ilość karmy (np. 20): ";
                int ilosc = wczytajLiczbe();
                schronisko.nakarmZwierze(id, ilosc);
            }
            else if(wybor == 3){
                cout << "\n Podaj ID zwierzaka do zabawy: ";
                int id = wczytajLiczbe();
                schronisko.bawSieZeZwierzeciem(id);
            }
            else if(wybor == 4){
                cout << "\n Podaj ID zwierzaka do uleczenia: ";
                int id=wczytajLiczbe();
                schronisko.uleczZwierze(id);
            }
            else if(wybor == 5){
                cout << "\n Podaj ID zwierzaka: ";
                int id = wczytajLiczbe();
                cout << "Podaj nowe imie: ";
                string noweImie;
                cin >> noweImie;
                schronisko.zmienImie(id, noweImie);
            }
            else if( wybor == 6){
                cout << "\n Podaj ID zwierzeka do adopcji: ";
                int id = wczytajLiczbe();
                schronisko.adoptujZwierze(id);

            }
            else if(wybor  == 7){
                schronisko.sortujPoGlodzie();
            }
            else if(wybor==8){
                schronisko.nastepnydzien();
            }
            else if (wybor == 9) {
                schronisko.zapiszGre();
            }
            else if (wybor == 10) {
                schronisko.wczytajGre();
            }
            else{
                throw invalid_argument("Nieznana opcja w menu!");
            }
        }
        catch (const exception& e){
            cout << endl << CZERWONY << POGRUB << "[BLAD / WYJATEK]: " << e.what() << RESET << endl;
        }

        pauza();
    }

    return 0;
}