#include <iostream>
#include <windows.h>
#include <fstream>
#include <string>
#include <cstdlib>
#include <sstream>
#include <vector>
#include <cstdio>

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

void wczytajZPlikuUzytkownikow(vector<Uzytkownik> &uzytkownicy)
{
    string linia;
    fstream plik;
    plik.open("Uzytkownicy.txt", ios::in);


    if (plik.good())
    {
        while (getline(plik, linia))
        {
            stringstream strumien(linia);
            string dane;
            Uzytkownik wczytanyUzytkownik;


            getline(strumien, dane, '|');
            wczytanyUzytkownik.idOsoby = stoi(dane);
            getline(strumien, dane, '|');
            wczytanyUzytkownik.nazwa = dane;
            getline(strumien, dane, '|');
            wczytanyUzytkownik.haslo = dane;

            uzytkownicy.push_back(wczytanyUzytkownik);
        }
        plik.close();
    }
}
void wczytajZPlikuOsoby(vector<Osoba> &osoby,int idZalogowanegoUzytkownika)
{
    string linia;
    fstream plik;
    plik.open("Ksiazka_adresowa.txt", ios::in);

    if (plik.good())
    {
        while (getline(plik, linia))
        {
            stringstream strumien(linia);
            string dane;
            Osoba wczytanaOsoba;

            int idOsobyZalogowanej = 0;

            getline(strumien, dane, '|');
            idOsobyZalogowanej = stoi(dane);
            getline(strumien, dane, '|');
            wczytanaOsoba.idOsoby = stoi(dane);
            getline(strumien, dane, '|');
            wczytanaOsoba.imie = dane;
            getline(strumien, dane, '|');
            wczytanaOsoba.nazwisko = dane;
            getline(strumien, dane, '|');
            wczytanaOsoba.numerTelefonu = dane;
            getline(strumien, dane, '|');
            wczytanaOsoba.adres = dane;
            getline(strumien, dane, '|');
            wczytanaOsoba.email = dane;

            if (idOsobyZalogowanej == idZalogowanegoUzytkownika)
            {
                osoby.push_back(wczytanaOsoba);
            }
        }
        plik.close();
    }
}

void wczytajZPlikuOsobyWszystkie(vector<Osoba> &osoby)
{
    string linia;
    fstream plik;
    plik.open("Ksiazka_adresowa.txt", ios::in);

    if (plik.good())
    {
        while (getline(plik, linia))
        {
            stringstream strumien(linia);
            string dane;
            Osoba wczytanaOsoba;

            int idOsobyZalogowanej = 0;

            getline(strumien, dane, '|');
            idOsobyZalogowanej = stoi(dane);
            getline(strumien, dane, '|');
            wczytanaOsoba.idOsoby = stoi(dane);
            getline(strumien, dane, '|');
            wczytanaOsoba.imie = dane;
            getline(strumien, dane, '|');
            wczytanaOsoba.nazwisko = dane;
            getline(strumien, dane, '|');
            wczytanaOsoba.numerTelefonu = dane;
            getline(strumien, dane, '|');
            wczytanaOsoba.adres = dane;
            getline(strumien, dane, '|');
            wczytanaOsoba.email = dane;

            osoby.push_back(wczytanaOsoba);

        }
        plik.close();
    }
}

int pobierzOstatnieIdOsobyZPliku()
{
    int ostatnieId = 0;
    string linia;
    fstream plik;
    plik.open("Ksiazka_adresowa.txt", ios::in);

    if (plik.good())
    {
        while (getline(plik, linia))
        {
            stringstream strumien(linia);
            string dane;

            getline(strumien, dane, '|');
            getline(strumien, dane, '|');

            if (!dane.empty())
            {
                ostatnieId = stoi(dane);
            }
        }
        plik.close();
    }
    return ostatnieId;
}

void rejestracja(vector<Uzytkownik> &uzytkownicy)

{
    Uzytkownik nowyUzytkownik;
    string podanaNazwa;

    cout << "Podaj nazwe uzytkownika: ";
    podanaNazwa = wczytajLinie();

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

    fstream plik;
    plik.open("Uzytkownicy.txt", ios::out | ios::app);

    if (plik.good())
    {
        plik << nowyUzytkownik.idOsoby << "|" << nowyUzytkownik.nazwa << "|" << nowyUzytkownik.haslo << endl;
        plik.close();

        cout << "Uzytkownik zostal dodany!" << endl;
    }
    else
    {
        cout << "Nie udalo sie otworzyc pliku i zapisac danych." << endl;
    }
}

void zmienHaslo(vector<Uzytkownik> &uzytkownicy, int idZalogowanegoUzytkownika)
{
    string noweHaslo;
    cout << "Podaj nowe haslo: ";
    cin >> noweHaslo;

    for (size_t i = 0; i < uzytkownicy.size(); i++)
    {

        if (uzytkownicy[i].idOsoby == idZalogowanegoUzytkownika)
        {
            uzytkownicy[i].haslo = noweHaslo;
            cout << "Haslo zostalo zmienione." << endl;
            break;
        }
    }

    fstream plik;
    plik.open("Uzytkownicy.txt", ios::out);
    if (plik.good())
    {
        for (size_t i = 0; i < uzytkownicy.size(); i++)
        {
            plik << uzytkownicy[i].idOsoby << "|"
                 << uzytkownicy[i].nazwa << "|"
                 << uzytkownicy[i].haslo << endl;
        }
        plik.close();
    }
    else
    {
        cout << "Nie udalo sie otworzyc pliku do zapisu." << endl;
    }
}


int logowanie(const vector<Uzytkownik> &uzytkownicy)
{
    string podanaNazwa, podaneHaslo;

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
                cout << "Zostales zalogowany pomyślnie!" << endl;
                return uzytkownicy[i].idOsoby;
            }
            else
            {
                cout << "Hasło nieprawidłowe." << endl;
                return 0;
            }
        }
    }

    cout << "Nie znaleziono użytkownika o takiej nazwie." << endl;
    return 0;
}


void dodajOsobe(vector<Osoba> &osoby,int idZalogowanegoUzytkownika)
{
    Osoba nowaOsoba;

    cout << "Imie: ";
    nowaOsoba.imie = wczytajLinie();
    cout << "Nazwisko: ";
    nowaOsoba.nazwisko = wczytajLinie();
    cout << "Numer telefonu: ";
    nowaOsoba.numerTelefonu = wczytajLinie();
    cout << "Adres: ";
    nowaOsoba.adres = wczytajLinie();
    cout << "Email: ";
    nowaOsoba.email = wczytajLinie();

    nowaOsoba.idOsoby = pobierzOstatnieIdOsobyZPliku() + 1;

    osoby.push_back(nowaOsoba);

    fstream plik;
    plik.open("Ksiazka_adresowa.txt", ios::out | ios::app);

    if (plik.good())
    {
        plik << idZalogowanegoUzytkownika << "|" << nowaOsoba.idOsoby << "|" << nowaOsoba.imie << "|" << nowaOsoba.nazwisko << "|"
             << nowaOsoba.numerTelefonu << "|" << nowaOsoba.adres << "|" << nowaOsoba.email << "|" << endl;
        plik.close();
        cout << "Osoba zostala dodana!" << endl;
    }
    else
    {
        cout << "Nie udalo sie otworzyc pliku i zapisac danych." << endl;
    }
}

void wyszukajOsobePoImieniu(const vector<Osoba> &osoby,int idZalogowanegoUzytkownika)
{
    string imie;
    cout << "Podaj imie: ";
    imie = wczytajLinie();
    bool znaleziono = false;

    for (const Osoba &osoba : osoby)
    {
        if (osoba.imie == imie)
        {
            cout << "IdUzytkownika: " << idZalogowanegoUzytkownika << endl;
            cout << "Id: " << osoba.idOsoby << endl;
            cout << "Imie: " << osoba.imie << endl;
            cout << "Nazwisko: " << osoba.nazwisko << endl;
            cout << "Numer telefonu: " << osoba.numerTelefonu << endl;
            cout << "Adres: " << osoba.adres << endl;
            cout << "Email: " << osoba.email << endl;
            cout << "-------------------" << endl;
            znaleziono = true;
        }
    }

    if (!znaleziono)
    {
        cout << "Nie ma takiej osoby w bazie." << endl;
    }
}

void wyszukajOsobePoNazwisku(const vector<Osoba> &osoby,int idZalogowanegoUzytkownika)
{
    string nazwisko;
    cout << "Podaj nazwisko: ";
    nazwisko = wczytajLinie();
    bool znaleziono = false;

    for (const Osoba &osoba : osoby)
    {
        if (osoba.nazwisko == nazwisko)
        {
            cout << "IdUzytkownika: " << idZalogowanegoUzytkownika << endl;
            cout << "Id: " << osoba.idOsoby << endl;
            cout << "Imie: " << osoba.imie << endl;
            cout << "Nazwisko: " << osoba.nazwisko << endl;
            cout << "Numer telefonu: " << osoba.numerTelefonu << endl;
            cout << "Adres: " << osoba.adres << endl;
            cout << "Email: " << osoba.email << endl;
            cout << "-------------------" << endl;
            znaleziono = true;
        }
    }

    if (!znaleziono)
    {
        cout << "Nie ma takiej osoby w bazie." << endl;
    }
}


void wyswietlWszystkieOsoby(const vector<Osoba> &osoby, int idZalogowanegoUzytkownika)
{
    if (osoby.empty())
    {
        cout << "Baza jest pusta." << endl;
    }
    else
    {
        for (const Osoba &osoba : osoby)
        {
            cout << "IdUzytkownika: " << idZalogowanegoUzytkownika << endl;
            cout << "Id: " << osoba.idOsoby << endl;
            cout << "Imie: " << osoba.imie << endl;
            cout << "Nazwisko: " << osoba.nazwisko << endl;
            cout << "Numer telefonu: " << osoba.numerTelefonu << endl;
            cout << "Adres: " << osoba.adres << endl;
            cout << "Email: " << osoba.email << endl;
            cout << "-------------------" << endl;
        }
    }
}

void edytujOsobe(vector<Osoba> &osoby, int idZalogowanegoUzytkownika)
{
    int idDoModyfikacji = 0;
    cout << "Podaj ID osoby, ktora chcesz edytowac: ";
    cin >> idDoModyfikacji;
    cin.ignore();

    bool znaleziono = false;
    Osoba zaktualizowanaOsoba;

    for (size_t i = 0; i < osoby.size(); i++)
    {
        if (osoby[i].idOsoby == idDoModyfikacji)
        {
            znaleziono = true;
            cout << "Podaj, ktora dana chcesz zmienic: " << endl;
            cout << "1. Imie" << endl;
            cout << "2. Nazwisko" << endl;
            cout << "3. Numer telefonu" << endl;
            cout << "4. Adres" << endl;
            cout << "5. Email" << endl;
            cout << "9. Wyjscie do poprzedniego menu" << endl;
            cout << "-------------------" << endl;

            char wybor = wczytajZnak();

            if (wybor == '9')
            {
                cout << "Powrot do menu glownego." << endl;
                return;
            }

            if (wybor >= '1' && wybor <= '5')
            {
                cout << "Podaj nowa wartosc: ";
                string nowaWartosc = wczytajLinie();

                switch(wybor)
                {
                case '1':
                    osoby[i].imie = nowaWartosc;
                    cout << "Imie zostalo zmienione na: " << osoby[i].imie << endl;
                    break;
                case '2':
                    osoby[i].nazwisko = nowaWartosc;
                    cout << "Nazwisko zostalo zmienione na: " << osoby[i].nazwisko << endl;
                    break;
                case '3':
                    osoby[i].numerTelefonu = nowaWartosc;
                    cout << "Numer tel. zostal zmieniony na: " << osoby[i].numerTelefonu << endl;
                    break;
                case '4':
                    osoby[i].adres = nowaWartosc;
                    cout << "Adres zostal zmieniony na: " << osoby[i].adres << endl;
                    break;
                case '5':
                    osoby[i].email = nowaWartosc;
                    cout << "Email zostal zmieniony na: " << osoby[i].email << endl;
                    break;
                }
                zaktualizowanaOsoba = osoby[i];
            }
            else
            {
                cout << "Nie ma takiej opcji w menu." << endl;
                return;
            }
            break;
        }
    }

    if (!znaleziono)
    {
        cout << "Nie znaleziono osoby o takim ID." << endl;
        return;
    }

    fstream plikOdczyt, plikZapis;
    plikOdczyt.open("Ksiazka_adresowa.txt", ios::in);
    plikZapis.open("Ksiazka_adresowa_tymczasowa.txt", ios::out);
    if (plikOdczyt.good() && plikZapis.good())
    {
        string linia;
        while (getline(plikOdczyt, linia))
        {
            if (linia.empty()) continue;

            stringstream strumien(linia);
            string dane;

            getline(strumien, dane, '|');
            int idUzytkownikaWPliku = stoi(dane);

            getline(strumien, dane, '|');
            int idOsobyWPliku = stoi(dane);

            if (idOsobyWPliku == idDoModyfikacji)
            {
                plikZapis << idUzytkownikaWPliku << "|"
                          << zaktualizowanaOsoba.idOsoby << "|"
                          << zaktualizowanaOsoba.imie << "|"
                          << zaktualizowanaOsoba.nazwisko << "|"
                          << zaktualizowanaOsoba.numerTelefonu << "|"
                          << zaktualizowanaOsoba.adres << "|"
                          << zaktualizowanaOsoba.email << "|"
                          << endl;
            }
            else
            {
                plikZapis << linia << endl;
            }
        }
        plikOdczyt.close();
        plikZapis.close();

        remove("Ksiazka_adresowa.txt");
        rename("Ksiazka_adresowa_tymczasowa.txt", "Ksiazka_adresowa.txt");
    }
    else
    {
        cout << "Nie udalo sie otworzyc plikow w celu aktualizacji danych." << endl;
    }
}

void usunOsobe(vector<Osoba> &osoby, int idZalogowanegoUzytkownika)
{
    int idDoUsuniecia = 0;
    cout << "Podaj ID osoby, ktora chcesz usunac: ";
    cin >> idDoUsuniecia;
    cin.ignore();

    bool znaleziono = false;

    for (size_t i = 0; i < osoby.size(); i++)
    {
        if (osoby[i].idOsoby == idDoUsuniecia)
        {
            osoby.erase(osoby.begin() + i);
            cout << "Osoba o ID " << idDoUsuniecia << " zostala usunieta." << endl;
            znaleziono = true;
            break;
        }
    }

    if (!znaleziono)
    {
        cout << "Nie znaleziono osoby o takim ID." << endl;
        return;
    }

    fstream plikOdczyt, plikZapis;
    plikOdczyt.open("Ksiazka_adresowa.txt", ios::in);
    plikZapis.open("Ksiazka_adresowa_tymczasowa.txt", ios::out);

    if (plikOdczyt.good() && plikZapis.good())
    {
        string linia;
        while (getline(plikOdczyt, linia))
        {
            if (linia.empty()) continue;

            stringstream strumien(linia);
            string dane;

            getline(strumien, dane, '|');

            getline(strumien, dane, '|');
            int idOsobyWPliku = stoi(dane);


            if (idOsobyWPliku == idDoUsuniecia)
            {
                continue;
            }
            else
            {
                plikZapis << linia << endl;
            }
        }
        plikOdczyt.close();
        plikZapis.close();

        remove("Ksiazka_adresowa.txt");
        rename("Ksiazka_adresowa_tymczasowa.txt", "Ksiazka_adresowa.txt");
    }
    else
    {
        cout << "Nie udalo sie otworzyc plikow w celu aktualizacji danych." << endl;
    }
}

int main()
{
    vector<Osoba> osoby;
    vector<Uzytkownik> uzytkownicy;
    char wybor;

    int idZalogowanegoUzytkownika = 0;
    wczytajZPlikuUzytkownikow(uzytkownicy);

    wczytajZPlikuOsoby(osoby,idZalogowanegoUzytkownika);

    while (true)
    {
        if (idZalogowanegoUzytkownika == 0)
        {
            system("cls");
            cout << "=== PANEL UZYTKOWNIKA ===" << endl;
            cout << "1. Rejestracja" << endl;
            cout << "2. Logowanie" << endl;
            cout << "9. Koniec pracy" << endl;
            cout << "Twoj wybor: ";

            wybor = wczytajZnak();

            switch(wybor)
            {
            case '1':
                rejestracja(uzytkownicy);
                break;
            case '2':
                idZalogowanegoUzytkownika = logowanie(uzytkownicy);
                if (idZalogowanegoUzytkownika > 0)
                {
                    osoby.clear();
                    wczytajZPlikuOsoby(osoby, idZalogowanegoUzytkownika);
                }
                break;
            case '9':
                cout << "Koniec programu." << endl;
                exit(0);
            default:
                cout << "Nie ma takiej opcji w menu." << endl;
            }
        }
        else
        {
            system("cls");
            cout << "=== KSIAZKA ADRESOWA (Zalogowany ID: " << idZalogowanegoUzytkownika << ") ===" << endl;
            cout << "1. Dodaj adresata" << endl;
            cout << "2. Wyszukaj adresata po imieniu" << endl;
            cout << "3. Wyszukaj adresata po nazwisku" << endl;
            cout << "4. Wyswietl wszystkich adresatow" << endl;
            cout << "5. Usun adresata" << endl;
            cout << "6. Edytuj adresata" << endl;
            cout << "7. Zmien haslo" << endl;
            cout << "8. Wyloguj sie" << endl;
            cout << "Twoj wybor: ";

            wybor = wczytajZnak();

            switch(wybor)
            {
            case '1':
                dodajOsobe(osoby, idZalogowanegoUzytkownika);
                break;
            case '2':
                wyszukajOsobePoImieniu(osoby,idZalogowanegoUzytkownika);
                break;
            case '3':
                wyszukajOsobePoNazwisku(osoby, idZalogowanegoUzytkownika);
                break;
            case '4':
                wyswietlWszystkieOsoby(osoby,idZalogowanegoUzytkownika);
                break;
            case '5':
                usunOsobe(osoby,idZalogowanegoUzytkownika);
                break;
            case '6':
                edytujOsobe(osoby,idZalogowanegoUzytkownika);
                break;
            case '7':
                zmienHaslo(uzytkownicy,idZalogowanegoUzytkownika);
                break;
            case '8':
                idZalogowanegoUzytkownika = 0;
                cout << "Wylogowano pomyslnie." << endl;
                osoby.clear();
                break;
            default:
                cout << "Nie ma takiej opcji w menu." << endl;
            }
            system("pause");
        }
    }


    return 0;

}
