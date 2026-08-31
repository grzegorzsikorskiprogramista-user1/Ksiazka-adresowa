#include <iostream>
#include <windows.h>
#include <fstream>
#include <string>
#include <cstdlib>
#include <sstream>
#include <vector>

using namespace std;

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

void dodajOsobe(vector<Osoba> &osoby)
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

void wczytajZPlikuOsoby(vector<Osoba> &osoby)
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

void wyszukajOsobePoImieniu(const vector<Osoba> &osoby)
{
    string imie;
    cout << "Podaj imie: ";
    imie = wczytajLinie();
    bool znaleziono = false;

    for (const Osoba &osoba : osoby)
    {
        if (osoba.imie == imie)
        {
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

void wyszukajOsobePoNazwisku(const vector<Osoba> &osoby)
{
    string nazwisko;
    cout << "Podaj nazwisko: ";
    nazwisko = wczytajLinie();
    bool znaleziono = false;

    for (const Osoba &osoba : osoby)
    {
        if (osoba.nazwisko == nazwisko)
        {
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
        cout << "Nie ma takiego nazwiska w bazie." << endl;
    }
}

void wyswietlWszystkieOsoby(const vector<Osoba> &osoby)
{
    if (osoby.empty())
    {
        cout << "Baza jest pusta." << endl;
    }
    else
    {
        for (const Osoba &osoba : osoby)
        {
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


void usunOsobe(vector<Osoba> &osoby)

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

            cout << "Osoba o ID " << idDoUsuniecia << " zostala usunieta z pamieci programu." << endl;
            znaleziono = true;
            break;
        }
    }

    if (!znaleziono)
    {
        cout << "Nie znaleziono osoby o takim ID." << endl;
    }
}

void edytujOsobe(vector<Osoba> &osoby)
{
    int idDoModyfikacji = 0;
    cout << "Podaj ID osoby, ktora chcesz edytowac: ";
    cin >> idDoModyfikacji;
    cin.ignore();

    bool znaleziono = false;

    for (size_t i = 0; i < osoby.size(); i++)
    {
        if (osoby[i].idOsoby == idDoModyfikacji)
        {
            znaleziono = true;
            cout << "odaj, ktora dana chcesz zmienic: " << endl;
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
                    osoby[i].numerTelefonu = nowaWartosc; //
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
            }
            else
            {
                cout << "Nie ma takiej opcji w menu." << endl;
            }
            break;
        }
    }

    if (!znaleziono)
    {
        cout << "Nie znaleziono osoby o takim ID." << endl;
    }
}



int main()
{
    vector<Osoba> osoby;
    char wybor;

    wczytajZPlikuOsoby(osoby);

    while(true)
    {
        system("cls");
        cout << "=== KSIAZKA ADRESOWA ===" << endl;
        cout << "1. Dodaj osobe" << endl;
        cout << "2. Wyszukiwanie po imieniu " << endl;
        cout << "3. Wyszukiwanie po nazwisku " << endl;
        cout << "4. Wyswietl wszystkie osoby " << endl;
        cout << "5. Usun osobe " << endl;
        cout << "6. Edytuj osobe " << endl;
        cout << "9. Zakoncz program" << endl;
        cout << "Twoj wybor: ";

        wybor = wczytajZnak();

        switch(wybor)
        {
        case '1':
            dodajOsobe(osoby);
            break;
        case '2':
            wyszukajOsobePoImieniu(osoby);
            break;
        case '3':
            wyszukajOsobePoNazwisku(osoby);
            break;
        case '4':
            wyswietlWszystkieOsoby(osoby);
            break;
        case '5':
            usunOsobe(osoby);
            break;
        case '6':
            edytujOsobe(osoby);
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

//Zadanie 2
//#include <iostream>
//#include <windows.h>
//#include <string>
//#include <vector>
//#include <fstream>
//#include <sstream>
//
//using namespace std;
//
//struct Osoba
//{
//    int idOsoby ;
//    string imie, nazwisko, adres, email, numerTelefonu;
//};
//
//string wczytajLinie()
//{
//    string wejscie = "";
//    getline(cin,wejscie);
//    return wejscie;
//}
//
//void wczytajZPlikuOsoby(vector<Osoba> &osoby)
//
//{
//    fstream plik;
//    plik.open("Ksiazka_adresowa-przed konwersja.txt", ios::in);
//
//    if (plik.good())
//    {
//        Osoba wczytanaOsoba;
//        string linia;
//        int numerLinii = 1;
//
//        while (getline(plik, linia))
//        {
//            switch(numerLinii)
//            {
//            case 1:
//                wczytanaOsoba.idOsoby = stoi(linia);
//                break;
//            case 2:
//                wczytanaOsoba.imie = linia;
//                break;
//            case 3:
//                wczytanaOsoba.nazwisko = linia;
//                break;
//            case 4:
//                wczytanaOsoba.numerTelefonu = linia;
//                break;
//            case 5:
//                wczytanaOsoba.adres = linia;
//                break;
//            case 6:
//                wczytanaOsoba.email = linia;
//                break;
//            }
//
//            if (numerLinii == 6)
//            {
//                osoby.push_back(wczytanaOsoba);
//                numerLinii = 1;
//            }
//            else
//            {
//                numerLinii++;
//            }
//        }
//        plik.close();
//    }
//    else
//    {
//        cout << "Nie udalo sie otworzyc pliku Ÿródlowego do odczytu." << endl;
//    }
//}
//
//void konwersjaPliku(vector<Osoba> &osoby)
//{
//    fstream plik;
//    plik.open("Ksiazka_adresowa-konwersja.txt", ios::out );
//
//    if (plik.good())
//    {
//        for (const Osoba &osoba : osoby)
//        {
//            plik << osoba.idOsoby << "|"
//                 << osoba.imie << "|"
//                 << osoba.nazwisko << "|"
//                 << osoba.numerTelefonu << "|"
//                 << osoba.adres << "|"
//                 << osoba.email << "|" << endl;
//        }
//        plik.close();
//        cout << "Konwersja zakonczona sukcesem! " << endl;
//    }
//    else
//    {
//        cout << "Nie udalo sie otworzyc pliku i zapisac danych." << endl;
//    }
//
//}
//
//int main()
//{
//    vector<Osoba> osoby;
//
//    wczytajZPlikuOsoby(osoby);
//    konwersjaPliku(osoby);
//
//    return 0;
//}
