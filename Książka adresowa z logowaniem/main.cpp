#include <iostream>
#include <windows.h>
#include <fstream>
#include <string>
#include <cstdlib>
#include <sstream>
#include <vector>

using namespace std;

struct Uzytkownik
{
    int idOsoby ;
    string nazwa,haslo;
};

struct Osoba
{
    int idOsoby ;
    string imie, nazwisko, adres, email, numerTelefonu;
};

string wczytajLinie()
{
    string wejscie = "";
    getline(cin,wejscie);
    return wejscie;
}

char wczytajZnak()
{
    string wejscie = "";
    char znak = {0};

    while(true)
    {
        getline(cin, wejscie);

        if (wejscie.length() == 1)
        {
            znak = wejscie[0];
            break;
        }
        cout << "To nie jest pojedynczy znak. Sprobuj ponownie: ";
    }
    return znak;
}

void rejestracja(vector<Uzytkownik> &uzytkownicy)

{
    Uzytkownik nowyUzytkownik;
    string podanaNazwa;

    cout << "Podaj nazwe uzytkownika: ";
    podanaNazwa = wczytajLinie();

    // Sprawdzamy czy u¿ytkownik ju¿ istnieje
    bool nazwaZajeta = true;
    while (nazwaZajeta)
    {
        nazwaZajeta = false;
        for (size_t i = 0; i < uzytkownicy.size(); i++)
        {
            if (uzytkownicy[i].nazwa == podanaNazwa)
            {
                cout << "Taki uzytkownik juz istnieje. Wpisz inna nazwe: ";
                podanaNazwa = wczytajLinie();
                nazwaZajeta = true;
            }
        }
    }

    nowyUzytkownik.nazwa = podanaNazwa;

    cout << "Podaj haslo: ";
    nowyUzytkownik.haslo = wczytajLinie();

    if (uzytkownicy.empty())
    {
        nowyUzytkownik.idOsoby = 1;
    }
    else
    {
        nowyUzytkownik.idOsoby = uzytkownicy.back().idOsoby + 1;
    }

    uzytkownicy.push_back(nowyUzytkownik);

    cout << "Konto zostalo zalozone pomyslnie!" << endl;
}


void logowanie(const vector<Uzytkownik> &uzytkownicy)
{
    Uzytkownik nowyUzytkownik;
    string podanaNazwa,podaneHaslo;

    cout << "Podaj nazwe uzytkownika: ";
    podanaNazwa = wczytajLinie();

        for (size_t i = 0; i < uzytkownicy.size(); i++)
        {
            if (uzytkownicy[i].nazwa == podanaNazwa)
            {
                cout << "Podaj haslo: ";
                podaneHaslo = wczytajLinie();

                if (uzytkownicy[i].haslo == podaneHaslo)
                {
                    cout << "Zostales zalogowany " << endl;
                }
            }
        }
}

void dodajOsobe(vector<Osoba> &osoby)
{
    Osoba nowaOsoba;

    cout << "Imie: ";
    nowaOsoba.imie = wczytajLinie();
//    cout << "Nazwisko: ";
//    nowaOsoba.nazwisko = wczytajLinie();
//    cout << "Numer telefonu: ";
//    nowaOsoba.numerTelefonu = wczytajLinie();
//    cout << "Adres: ";
//    nowaOsoba.adres = wczytajLinie();
//    cout << "Email: ";
//    nowaOsoba.email = wczytajLinie();

    if (osoby.empty())
    {
        nowaOsoba.idOsoby = 1;
    }
    else
    {
        nowaOsoba.idOsoby = osoby.back().idOsoby + 1;
    }

    osoby.push_back(nowaOsoba);

    fstream plik;
    plik.open("Ksiazka_adresowa.txt", ios::out | ios::app);

    if (plik.good())
    {
        plik << nowaOsoba.idOsoby << "|" << nowaOsoba.imie << "|" << nowaOsoba.nazwisko << "|"
             << nowaOsoba.numerTelefonu << "|" << nowaOsoba.adres << "|" << nowaOsoba.email << "|" << endl;
        plik.close();
        cout << "Osoba zostala dodana!" << endl;
    }
    else
    {
        cout << "Nie udalo sie otworzyc pliku i zapisac danych." << endl;
    }
}

int main()
{
    vector<Uzytkownik> uzytkownicy;
    char wybor;

//    wczytajZPlikuOsoby(osoby);

    while(true)
    {
        system("cls");
        cout << "=== KSIAZKA ADRESOWA ===" << endl;
        cout << "1. Rejestracja" << endl;
        cout << "2. Logowanie " << endl;
        cout << "9. Koniec pracy" << endl;
        cout << "Twoj wybor: ";

        wybor = wczytajZnak();

        switch(wybor)
        {
        case '1':
            rejestracja(uzytkownicy);
            break;
        case '2':
            logowanie(uzytkownicy);
            break;
        case '9':
            cout << "Koniec programu." << endl;
            exit(0);
        default:
            cout << "Nie ma takiej opcji w menu." << endl;
        }

        system("pause");
    }

    return 0;

}
