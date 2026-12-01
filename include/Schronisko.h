#ifndef SCHRONISKO_H
#define SCHRONISKO_H

#include <vector>
#include <memory>
#include <string>
#include "Zwierze.h"

class Schronisko{
    private:
        std::vector<std::unique_ptr<Zwierze>> podopieczni;
        int zapasKarmy;
        int dzien;
        int licznikZgonow;

        Zwierze* znajdzZwierze(int id) const;

    public:
        Schronisko();
        
        int getDzien() const;
        int getZapasKarmy() const;
        int getLicznikZgonow() const;
        bool czyPuste() const;

        void przyjmijZwierze(std::unique_ptr<Zwierze> noweZwierze);
        void adoptujZwierze(int id);
        void zmienImie(int id, const std::string& noweImie);
        void wyswietlWszystkie() const;
        void sortujPoGlodzie();

        void nakarmZwierze(int id, int ilosc);
        void bawSieZeZwierzeciem(int id);
        void uleczZwierze(int id);
        void nastepnydzien();

        void zapiszGre(const std::string& nazwaPliku = "zapis.txt") const;
        void wczytajGre(const std::string& nazwaPliku = "zapis.txt");
};

#endif