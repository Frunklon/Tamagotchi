#include <iostream>
#include <algorithm>
#include <stdexcept>
#include <cstdlib>
#include "Schronisko.h"
#include <fstream>
#include "Pies.h"
#include "Kot.h"
#include "Kon.h"

using namespace std;

Schronisko::Schronisko() : zapasKarmy(100), dzien(1), licznikZgonow(0){}

int Schronisko::getDzien() const { return dzien; }
int Schronisko::getZapasKarmy() const { return zapasKarmy;}
int Schronisko::getLicznikZgonow() const {return licznikZgonow;}
bool Schronisko::czyPuste() const {return podopieczni.empty(); }

Zwierze* Schronisko::znajdzZwierze(int id) const{
    for(const auto& z : podopieczni){
        if(z->getId() == id){
            return z.get();
        }
    }
    throw runtime_error("Nie znaleźono zwierzecia o podanym ID.");
}

void Schronisko::przyjmijZwierze(unique_ptr<Zwierze> noweZwierze){
    for(const auto& z : podopieczni){
        if(*z == *noweZwierze){
            return throw runtime_error("Zwierzę o takim numerze ID jest już w schronisku");
        }
    }
    cout << "Przyjęto nowego podopiecznego: " << noweZwierze->getImie() << " (" << noweZwierze->getGatunek() << ")\n";
    noweZwierze->rysuj();
    podopieczni.push_back(move(noweZwierze));

}

void Schronisko::adoptujZwierze(int id){
    for (auto it = podopieczni.begin(); it != podopieczni.end(); ++it){
        if ((*it)->getId() == id){
            if(!(*it)->czyZyje()){
                throw runtime_error("Nie można adoptować matwego zwierzaęcia");
            }
            if(!(*it)-> getZdrowie()){
                throw runtime_error("Zwierze jest chore!! Najpierw je ulecz przed adopcja. ");
            }
            if((*it)->getGlod() > 70){
                throw runtime_error("Zwierze jest zbyt głodne. Nakarm je przed podróżą. ");
            }
            cout << "Sukces!<3 " << (*it) -> getImie() << " znalazł nowy dom!\n";
            
            podopieczni.erase(it);
            return;
        }


    }
    throw runtime_error("Nie znaleziono zwierzecia o podanym ID.");
}

void Schronisko::zmienImie(int id, const string& noweImie){
    if(noweImie.empty()){
        throw invalid_argument("Każde zwierzę musi mieć swoje imie. (Wypełnij pole)");
    }
    Zwierze* z = znajdzZwierze(id);
    if(!z-> czyZyje()){
        throw runtime_error("Nie można zmienic imienia martwemu zwierzeciu.");
    }
    z-> setImie(noweImie);
    cout << "Zmieniono imie na: " << z->getImie() << endl;

}

void Schronisko::wyswietlWszystkie() const{
    if(podopieczni.empty()){
        cout << "Schronisko jest obnecnie puste.\n";
        return;
    }
    for(const auto& z : podopieczni){
        cout << *z << endl;
    }
}

void Schronisko::sortujPoGlodzie(){
    sort(podopieczni.begin(), podopieczni.end(), [](const unique_ptr<Zwierze>& a, const unique_ptr<Zwierze>& b){
            return *a < *b;
        });
    cout << "Posortowano podopiecznych według poziomu głodu. (od najedzonych do głodnych)";
}

void Schronisko::nakarmZwierze(int id, int ilosc){
    if(ilosc <=0){
        throw invalid_argument("Ilość karmy musi być wieksza od zera!");
    }
    if( zapasKarmy < ilosc){
        throw runtime_error("Brak wystarczającej ilości karmy w magazynie. :(");

    }
    Zwierze* z = znajdzZwierze(id);
    if(!z->czyZyje()){
        throw runtime_error("To zwierze niestety już nie żyje (R.I.P)");
    }

    zapasKarmy -= ilosc;
    z -> nakarm(ilosc);
}

void Schronisko::bawSieZeZwierzeciem(int id){
    Zwierze* z = znajdzZwierze(id);
    if(!z->czyZyje()){
        throw runtime_error("To zwierze niestety już nie żyje (R.I.P)");
    }

    z->rysuj();
    z->bawSie();

    if(z->getGatunek() == "Kon"){
        vector<Zwierze*> towarzysze;
        for(const auto& inne : podopieczni){
            if (inne -> czyZyje() && inne->getGatunek() != "Kon"){
                towarzysze.push_back(inne.get());
            }
        }
        if(!towarzysze.empty() && (rand() % 2 ==0)){
            Zwierze* towarzysz = towarzysze[rand() % towarzysze.size()];
            cout << "\n[NIESPODZIANKA] " << towarzysz->getImie() << " (" << towarzysz->getGatunek()
                 <<") pobiegł(a) za Tobą do stajni i dotrzymał wam towarzystwa! (+5 szczescia)\n";
            
            towarzysz->rysuj();
            towarzysz->setSzczescie(towarzysz->getSzczescie() + 5);
        }
    }
}


void Schronisko::uleczZwierze(int id) {
    Zwierze* z = znajdzZwierze(id);

    if(!z->czyZyje()){
        throw runtime_error("Nie można uleczyć martwego zwierzecia...");

    }
    if(z->getZdrowie()){
        cout << z->getImie() << " jest już zdrowe! :D\n";
        return;
    }
    if (z->getGlod() >= 80) {
        throw runtime_error("Najpierw nakarm zwierzę przed leczeniem!");
    }
    z->ulecz();
    cout << z->getImie() << " otrzymał(a) leki i wróciło do zdrowia!\n";
}

void Schronisko::nastepnydzien(){
    dzien++;
    zapasKarmy += 30;
    cout << "\n=== NASTAL DZIEN " << dzien << " (Dostawa karmy: +30) ===\n";

    for (auto& z : podopieczni){
        if(z->czyZyje()){
            z->uplywDnia();
            if(!z->czyZyje()){
                licznikZgonow++;
                cout << "[R.I.P] Niestety, " << z->getImie() << " (" << z->getGatunek() << ") odeszło w nocy.... \n";
            }
        }
    }
}

void Schronisko::zapiszGre(const string& nazwaPliku) const {
    ofstream plik(nazwaPliku);
    if (!plik.is_open()) {
        throw runtime_error("Nie udało się otworzyć pliku do zapisu!");
    }

    plik << dzien << " " << zapasKarmy << " " << licznikZgonow << "\n";
    for (const auto& z : podopieczni) {
        plik << z->serializuj() << "\n";
    }
    cout << "Stan gry zostal zapisany do pliku '" << nazwaPliku << "'!\n";
}

void Schronisko::wczytajGre(const string& nazwaPliku) {
    ifstream plik(nazwaPliku);
    if (!plik.is_open()) {
        throw runtime_error("Brak pliku zapisu '" + nazwaPliku + "'!");
    }

    int nowyDzien, nowaKarma, noweZgony;
    if (!(plik >> nowyDzien >> nowaKarma >> noweZgony)) {
        throw runtime_error("Plik zapisu jest uszkodzony!");
    }

    vector<unique_ptr<Zwierze>> wczytane;
    string gatunek, imie;
    int id, glod, szczescie, energia, wiek, dniChoroby, unikalny;
    bool zdrowie, zyje;

    while (plik >> ws && plik.peek() != EOF) {

        if (!(plik >> gatunek >> id >> imie >> glod >> szczescie >> energia >> zdrowie>> zyje >> wiek >> dniChoroby >> unikalny)) {
            throw runtime_error("Uszkodzony rekord zwierzęcia!");
        }
        unique_ptr<Zwierze> z;
        if (gatunek == "Pies") {
            z = make_unique<Pies>(id, imie, unikalny);
        } else if (gatunek == "Kot") {
            z = make_unique<Kot>(id, imie, unikalny);
        } else if (gatunek == "Kon") {
            z = make_unique<Kon>(id, imie, unikalny);
        } else {
            throw runtime_error("Nieznany gatunek w pliku zapisu: " + gatunek);
        }

        z->wczytajStan(glod, szczescie, energia, zdrowie, zyje, wiek, dniChoroby);
        wczytane.push_back(move(z));
        
    }

        podopieczni = move(wczytane);
        dzien = nowyDzien;
        zapasKarmy = nowaKarma;
        licznikZgonow = noweZgony;
        cout << "Pomyślnie wczytano stan gry z pliku '" << nazwaPliku << "'!\n";

    
}
