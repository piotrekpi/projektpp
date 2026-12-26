#include <stdio.h>
#include <stdlib.h>

#define maksymalne_znaki_nazwy_lazika 60
#define maksymalne_znaki_nazwy_odcinka_testowego 80

typedef struct Proba {
    int numer_proby;
    char nazwa_lazika[maksymalne_znaki_nazwy_lazika];
    char nazwa_odcinka_testowego[maksymalne_znaki_nazwy_odcinka_testowego];
    int *pomiary;
    int liczba_zapisanych_pomiarow;
    int pojemnosc_tablicy;
} Proba;

int dodawanie_prob(int wynik) {
    int numer = 0;

    printf("Podaj numer proby: ");
    if (scanf("%d", &numer) != 1) {
        printf("Niepoprawne wejscie.\n");
        wynik = numer;
        return wynik;
    }

    if (numer <= 0) {
        printf("Numer musi byc dodatnia liczba calkowita.\n");
        return wynik;
    }

    return wynik + 1; 
}


int main(void) {
    int wynik = 0;

    wynik = dodawanie_prob(wynik);

    printf("Wynik: %d\n", wynik);

    return 0;
}
