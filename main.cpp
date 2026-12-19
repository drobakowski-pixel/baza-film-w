#include <stdio.h>    // Dołączenie standardowej biblioteki wejścia/wyjścia (obsługa printf, scanf, fopen)
#include <string.h>   // Dołączenie biblioteki do obsługi ciągów znaków (obsługa strcmp, strstr, strcspn, strcpy, strlen)
#include <stdlib.h>   // Dołączenie biblioteki standardowej

#ifdef _WIN32         // Warunek preprocesora: jeśli kompilujemy pod systemem Windows...
#include <windows.h>  // ...dołącz bibliotekę Windows (do ustawienia kodowania UTF-8 w konsoli)
#endif                // Koniec warunku dla systemu Windows

#define MAX_FILMOW 100               // Maksymalna liczba filmów przechowywanych w tablicy
#define DL_TEKSTU 50                 // Rozmiar bufora tekstowego (większy niż limit 35 znaków dla tytułu)
#define MAX_DL_TYTULU 35             // Maksymalna dozwolona długość tytułu filmu
#define LICZBA_GATUNKOW 20           // Liczba gatunków dostępnych w podmenu
#define NAZWA_PLIKU "baza_filmow.txt" // Nazwa pliku tekstowego przechowującego bazę danych

// Definicja struktury opisującej pojedynczy film
typedef struct {
    char tytul[DL_TEKSTU];    // Tytuł filmu (maks. 35 znaków + znak końca napisu '\0')
    char nosnik[DL_TEKSTU];   // Nośnik: Blu-ray, DVD lub stream
    char gatunek[DL_TEKSTU];  // Gatunek wybrany z listy 20 pozycji
    int rok;                  // Rok wydania (1950-2026)
    int ocena;                // Ocena w skali 1-10
} Film;                       // Alias struktury pozwalający pisać "Film" zamiast "struct Film"

// Wspólna tablica dostępnych gatunków używana przy dodawaniu i filtrowaniu
static const char *GATUNKI[LICZBA_GATUNKOW] = {
    "Dramat", "Komedia", "Thriller", "Horror", "Science Fiction (Sci-Fi)",
    "Fantasy", "Romans", "Akcji", "Przygodowy", "Kryminał",
    "Western", "Muzyczny", "Biograficzny", "Dokumentalny", "Animowany",
    "Familijny", "Sportowy", "Wojenny", "Psychologiczny", "Eksperymentalny"
};

// Prototypy funkcji używanych w programie
void wczytajZPliku(Film filmy[], int *liczbaFilmow);     // Wczytuje bazę filmów z pliku tekstowego
void zapiszDoPliku(Film filmy[], int liczbaFilmow);      // Zapisuje bazę filmów do pliku tekstowego
void dodajFilm(Film filmy[], int *liczbaFilmow);         // Dodaje nowy film z walidacją danych
void wyswietlFilmy(Film filmy[], int liczbaFilmow);      // Wyświetla wszystkie filmy w tabeli
void usunFilm(Film filmy[], int *liczbaFilmow);          // Usuwa wskazany film i przesuwa tablicę
void wyszukajPoTytule(Film filmy[], int liczbaFilmow);   // Wyszukuje filmy po tytule lub jego fragmencie
void filtrujPoNosniku(Film filmy[], int liczbaFilmow);   // Filtruje filmy według wybranego nośnika
void filtrujPoGatunku(Film filmy[], int liczbaFilmow);   // Filtruje filmy według wybranego gatunku
void czyscStrumien();                                    // Czyści bufor wejścia klawiatury

int main() {
    // Ustawienie kodowania UTF-8 w konsoli systemu Windows dla poprawnych polskich znaków
    #ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8); // Wyjście konsoli w UTF-8
    //SetConsoleInputCP(CP_UTF8);  // Wejście konsoli w UTF-8
    #endif

    Film filmy[MAX_FILMOW]; // Tablica przechowująca filmy w pamięci programu
    int liczbaFilmow = 0;   // Aktualna liczba zapisanych filmów
    int wybor;              // Wybrana opcja menu głównego

    // Wczytanie danych z pliku przy starcie programu
    wczytajZPliku(filmy, &liczbaFilmow);

    // Pętla główna menu działająca aż do wybrania opcji 0
    do {
        printf("\n=== KATALOG FILMÓW ===\n");
        printf("1. Wyświetl wszystkie filmy\n");
        printf("2. Dodaj nowy film\n");
        printf("3. Usuń film\n");
        printf("4. Wyszukaj film po tytule\n");
        printf("5. Filtruj po nośniku\n");
        printf("6. Filtruj po gatunku\n");
        printf("0. Wyjście\n");
        printf("Wybierz opcję: ");

        // Sprawdzenie, czy wpisano liczbę całkowitą
        if (scanf("%d", &wybor) != 1) {
            printf("Błąd odczytu! Spróbuj ponownie.\n");
            czyscStrumien(); // Usunięcie błędnych znaków z bufora
            continue;        // Powrót do początku pętli menu
        }
        czyscStrumien(); // Usunięcie znaku nowej linii '\n' po scanf

        // Obsługa wybranej opcji z menu
        switch (wybor) {
            case 1:
                wyswietlFilmy(filmy, liczbaFilmow); // Wyświetlenie całej bazy
                break;
            case 2:
                dodajFilm(filmy, &liczbaFilmow);    // Dodanie nowego filmu
                zapiszDoPliku(filmy, liczbaFilmow); // Natychmiastowy zapis zmian do pliku
                break;
            case 3:
                usunFilm(filmy, &liczbaFilmow);     // Usunięcie wybranego filmu
                zapiszDoPliku(filmy, liczbaFilmow); // Natychmiastowy zapis zmian do pliku
                break;
            case 4:
                wyszukajPoTytule(filmy, liczbaFilmow); // Wyszukiwanie po tytule
                break;
            case 5:
                filtrujPoNosniku(filmy, liczbaFilmow); // Filtrowanie po nośniku
                break;
            case 6:
                filtrujPoGatunku(filmy, liczbaFilmow); // Filtrowanie po gatunku
                break;
            case 0:
                printf("Zapisywanie danych i zamykanie programu...\n");
                zapiszDoPliku(filmy, liczbaFilmow); // Zapis przed zakończeniem programu
                break;
            default:
                printf("Nieznana opcja! Wybierz liczbę z menu.\n");
                break;
        }
    } while (wybor != 0);

    return 0; // Poprawne zakończenie programu
}

// Czyści znaki pozostałe w buforze wejściowym aż do '\n' lub EOF
void czyscStrumien() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Wyświetla wszystkie filmy w sformatowanej tabeli
void wyswietlFilmy(Film filmy[], int liczbaFilmow) {
    if (liczbaFilmow == 0) {
        printf("\nBaza filmów jest pusta.\n");
        return;
    }

    printf("\n--- LISTA FILMÓW (%d) ---\n", liczbaFilmow);
    printf("%-3s | %-35s | %-10s | %-24s | %-4s | %-6s\n",
           "ID", "Tytuł", "Nośnik", "Gatunek", "Rok", "Ocena");
    printf("-----------------------------------------------------------------------------------------------\n");

    for (int i = 0; i < liczbaFilmow; i++) {
        printf("%-3d | %-35s | %-10s | %-24s | %-4d | %2d/10\n",
               i + 1, filmy[i].tytul, filmy[i].nosnik, filmy[i].gatunek, filmy[i].rok, filmy[i].ocena);
    }
}

// Dodaje nowy film do bazy z walidacją tytułu, nośnika, gatunku, roku i oceny
void dodajFilm(Film filmy[], int *liczbaFilmow) {
    // Sprawdzenie, czy osiągnięto limit pojemności tablicy
    if (*liczbaFilmow >= MAX_FILMOW) {
        printf("\nBaza jest pełna! Nie można dodać kolejnego filmu.\n");
        return;
    }

    Film nowy;               // Tymczasowa struktura na dane nowego filmu
    char buforTytulu[DL_TEKSTU]; // Bufor pozwalający wykryć przekroczenie 35 znaków

    printf("\n--- DODAWANIE FILMU ---\n");

    // 1. Wprowadzenie i walidacja tytułu (maksymalnie 35 znaków)
    do {
        printf("Podaj tytuł (maks. %d znaków): ", MAX_DL_TYTULU);
        fgets(buforTytulu, DL_TEKSTU, stdin);         // Wczytanie tekstu wraz ze spacjami
        buforTytulu[strcspn(buforTytulu, "\n")] = 0;  // Usunięcie znaku nowej linii '\n'

        if (strlen(buforTytulu) == 0) {
            printf("Tytuł nie może być pusty! Spróbuj ponownie.\n");
        } else if (strlen(buforTytulu) > MAX_DL_TYTULU) {
            printf("Tytuł jest za długi (%zu znaków)! Maksymalnie %d znaków.\n",
                   strlen(buforTytulu), MAX_DL_TYTULU);
        } else {
            break; // Tytuł spełnia wymagania
        }
    } while (1);

    strcpy(nowy.tytul, buforTytulu); // Skopiowanie poprawnego tytułu do struktury

    // 2. Wybór nośnika z podmenu (Blu-ray, DVD, stream)
    int wyborNosnika = 0;
    do {
        printf("\nWybierz nośnik filmu:\n");
        printf("1. Blu-ray\n");
        printf("2. DVD\n");
        printf("3. stream\n");
        printf("Twój wybór: ");

        if (scanf("%d", &wyborNosnika) != 1) {
            printf("Błąd odczytu! Wpisz numer opcji (1-3).\n");
            czyscStrumien();
            wyborNosnika = 0;
            continue;
        }
        czyscStrumien();

        switch (wyborNosnika) {
            case 1:
                strcpy(nowy.nosnik, "Blu-ray"); // Przypisanie nośnika Blu-ray
                break;
            case 2:
                strcpy(nowy.nosnik, "DVD");     // Przypisanie nośnika DVD
                break;
            case 3:
                strcpy(nowy.nosnik, "stream");  // Przypisanie nośnika stream
                break;
            default:
                printf("Niepoprawna opcja! Wybierz 1, 2 lub 3.\n");
                wyborNosnika = 0;
                break;
        }
    } while (wyborNosnika < 1 || wyborNosnika > 3);

    // 3. Wybór gatunku z podmenu (1-20)
    int wyborGatunku = 0;
    do {
        printf("\nWybierz gatunek filmu:\n");
        for (int i = 0; i < LICZBA_GATUNKOW; i++) {
            printf("%2d. %s\n", i + 1, GATUNKI[i]);
        }
        printf("Twój wybór (1-%d): ", LICZBA_GATUNKOW);

        if (scanf("%d", &wyborGatunku) != 1) {
            printf("Błąd odczytu! Wpisz numer gatunku (1-%d).\n", LICZBA_GATUNKOW);
            czyscStrumien();
            wyborGatunku = 0;
            continue;
        }
        czyscStrumien();

        if (wyborGatunku < 1 || wyborGatunku > LICZBA_GATUNKOW) {
            printf("Niepoprawny numer gatunku! Wybierz liczbę od 1 do %d.\n", LICZBA_GATUNKOW);
        } else {
            strcpy(nowy.gatunek, GATUNKI[wyborGatunku - 1]); // Skopiowanie wybranego gatunku
            break;
        }
    } while (1);

    // 4. Wprowadzenie i walidacja roku wydania (1950-2026)
    do {
        printf("\nPodaj rok wydania (1950-2026): ");
        if (scanf("%d", &nowy.rok) != 1) {
            printf("Błąd odczytu! Wpisz poprawny rok.\n");
            czyscStrumien();
            nowy.rok = 0;
            continue;
        }
        czyscStrumien();

        if (nowy.rok < 1950 || nowy.rok > 2026) {
            printf("Rok musi mieścić się w przedziale od 1950 do 2026!\n");
        } else {
            break;
        }
    } while (1);

    // 5. Wprowadzenie i walidacja oceny (1-10)
    do {
        printf("\nPodaj ocenę (1-10): ");
        if (scanf("%d", &nowy.ocena) != 1) {
            printf("Błąd odczytu! Wpisz liczbę całkowitą.\n");
            czyscStrumien();
            nowy.ocena = 0;
            continue;
        }
        czyscStrumien();

        if (nowy.ocena < 1 || nowy.ocena > 10) {
            printf("Ocena musi być w przedziale od 1 do 10!\n");
        } else {
            break;
        }
    } while (1);

    // Zapisanie nowego filmu w tablicy i zwiększenie licznika filmów
    filmy[*liczbaFilmow] = nowy;
    (*liczbaFilmow)++;
    printf("\nFilm został pomyślnie dodany!\n");
}

// Usuwa film o podanym numerze ID (1..liczbaFilmow)
void usunFilm(Film filmy[], int *liczbaFilmow) {
    if (*liczbaFilmow == 0) {
        printf("\nBrak filmów do usunięcia.\n");
        return;
    }

    wyswietlFilmy(filmy, *liczbaFilmow); // Wyświetlenie listy z numerami ID
    int id;
    printf("Podaj numer (ID) filmu do usunięcia: ");
    if (scanf("%d", &id) != 1) {
        printf("Błąd odczytu!\n");
        czyscStrumien();
        return;
    }
    czyscStrumien();

    if (id < 1 || id > *liczbaFilmow) {
        printf("Nieprawidłowe ID.\n");
        return;
    }

    // Przesunięcie elementów w lewo, aby zamknąć lukę po usuniętym filmie
    for (int i = id - 1; i < *liczbaFilmow - 1; i++) {
        filmy[i] = filmy[i + 1];
    }

    (*liczbaFilmow)--; // Zmniejszenie liczby filmów o 1
    printf("Film został usunięty.\n");
}

// Wyszukuje filmy zawierające podany ciąg znaków w tytule
void wyszukajPoTytule(Film filmy[], int liczbaFilmow) {
    if (liczbaFilmow == 0) {
        printf("\nBaza jest pusta.\n");
        return;
    }

    char szukany[DL_TEKSTU];
    printf("Podaj tytuł (lub jego fragment) do wyszukania: ");
    fgets(szukany, DL_TEKSTU, stdin);
    szukany[strcspn(szukany, "\n")] = 0;

    int znaleziono = 0;
    printf("\n--- WYNIKI WYSZUKIWANIA ---\n");
    for (int i = 0; i < liczbaFilmow; i++) {
        if (strstr(filmy[i].tytul, szukany) != NULL) {
            printf("[%d] %s (%d) | Nośnik: %s | Gatunek: %s | Ocena: %d/10\n",
                   i + 1, filmy[i].tytul, filmy[i].rok, filmy[i].nosnik, filmy[i].gatunek, filmy[i].ocena);
            znaleziono++;
        }
    }

    if (znaleziono == 0) {
        printf("Nie znaleziono filmów pasujących do frazy \"%s\".\n", szukany);
    }
}

// Filtruje filmy według wybranego w podmenu nośnika
void filtrujPoNosniku(Film filmy[], int liczbaFilmow) {
    if (liczbaFilmow == 0) {
        printf("\nBaza jest pusta.\n");
        return;
    }

    int wyborNosnika = 0;
    char szukanyNosnik[DL_TEKSTU];

    do {
        printf("\nWybierz nośnik do filtrowania:\n");
        printf("1. Blu-ray\n");
        printf("2. DVD\n");
        printf("3. stream\n");
        printf("Twój wybór: ");

        if (scanf("%d", &wyborNosnika) != 1) {
            printf("Błąd odczytu! Wpisz numer opcji (1-3).\n");
            czyscStrumien();
            wyborNosnika = 0;
            continue;
        }
        czyscStrumien();

        switch (wyborNosnika) {
            case 1:
                strcpy(szukanyNosnik, "Blu-ray");
                break;
            case 2:
                strcpy(szukanyNosnik, "DVD");
                break;
            case 3:
                strcpy(szukanyNosnik, "stream");
                break;
            default:
                printf("Niepoprawna opcja! Wybierz 1, 2 lub 3.\n");
                wyborNosnika = 0;
                break;
        }
    } while (wyborNosnika < 1 || wyborNosnika > 3);

    int znaleziono = 0;
    printf("\n--- FILTRY DLA NOŚNIKA: %s ---\n", szukanyNosnik);
    for (int i = 0; i < liczbaFilmow; i++) {
        if (strcmp(filmy[i].nosnik, szukanyNosnik) == 0) {
            printf("[%d] %s (%d) | Gatunek: %s | Ocena: %d/10\n",
                   i + 1, filmy[i].tytul, filmy[i].rok, filmy[i].gatunek, filmy[i].ocena);
            znaleziono++;
        }
    }

    if (znaleziono == 0) {
        printf("Brak filmów na nośniku \"%s\".\n", szukanyNosnik);
    }
}

// Filtruje filmy według wybranego w podmenu gatunku
void filtrujPoGatunku(Film filmy[], int liczbaFilmow) {
    if (liczbaFilmow == 0) {
        printf("\nBaza jest pusta.\n");
        return;
    }

    int wyborGatunku = 0;
    do {
        printf("\nWybierz gatunek do filtrowania:\n");
        for (int i = 0; i < LICZBA_GATUNKOW; i++) {
            printf("%2d. %s\n", i + 1, GATUNKI[i]);
        }
        printf("Twój wybór (1-%d): ", LICZBA_GATUNKOW);

        if (scanf("%d", &wyborGatunku) != 1) {
            printf("Błąd odczytu! Wpisz numer gatunku (1-%d).\n", LICZBA_GATUNKOW);
            czyscStrumien();
            wyborGatunku = 0;
            continue;
        }
        czyscStrumien();

        if (wyborGatunku < 1 || wyborGatunku > LICZBA_GATUNKOW) {
            printf("Niepoprawny numer gatunku! Wybierz liczbę od 1 do %d.\n", LICZBA_GATUNKOW);
        } else {
            break;
        }
    } while (1);

    const char *szukanyGatunek = GATUNKI[wyborGatunku - 1];
    int znaleziono = 0;

    printf("\n--- FILTRY DLA GATUNKU: %s ---\n", szukanyGatunek);
    for (int i = 0; i < liczbaFilmow; i++) {
        if (strcmp(filmy[i].gatunek, szukanyGatunek) == 0) {
            printf("[%d] %s (%d) | Nośnik: %s | Ocena: %d/10\n",
                   i + 1, filmy[i].tytul, filmy[i].rok, filmy[i].nosnik, filmy[i].ocena);
            znaleziono++;
        }
    }

    if (znaleziono == 0) {
        printf("Brak filmów w gatunku \"%s\".\n", szukanyGatunek);
    }
}

// Wczytuje zapisane filmy z pliku tekstowego
void wczytajZPliku(Film filmy[], int *liczbaFilmow) {
    FILE *plik = fopen(NAZWA_PLIKU, "r"); // Otwarcie pliku tylko do odczytu
    if (plik == NULL) {
        *liczbaFilmow = 0; // Plik może jeszcze nie istnieć przy pierwszym uruchomieniu
        return;
    }

    int i = 0;
    // Odczyt linii w formacie: tytul;nosnik;gatunek;rok;ocena
    while (fscanf(plik, "%49[^;];%49[^;];%49[^;];%d;%d\n",
                  filmy[i].tytul, filmy[i].nosnik, filmy[i].gatunek, &filmy[i].rok, &filmy[i].ocena) == 5) {
        i++;
        if (i >= MAX_FILMOW) break; // Ochrona przed przepełnieniem tablicy
    }

    *liczbaFilmow = i; // Zapisanie liczby wczytanych filmów w zmiennej w main
    fclose(plik);      // Zamknięcie pliku
}

// Zapisuje całą bazę filmów do pliku tekstowego
void zapiszDoPliku(Film filmy[], int liczbaFilmow) {
    FILE *plik = fopen(NAZWA_PLIKU, "w"); // Otwarcie pliku do zapisu (nadpisuje zawartość)
    if (plik == NULL) {
        printf("Błąd: Nie można otworzyć pliku do zapisu!\n");
        return;
    }

    for (int i = 0; i < liczbaFilmow; i++) {
        fprintf(plik, "%s;%s;%s;%d;%d\n",
                filmy[i].tytul, filmy[i].nosnik, filmy[i].gatunek, filmy[i].rok, filmy[i].ocena);
    }

    fclose(plik); // Zamknięcie pliku
}
