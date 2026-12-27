#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

typedef struct Wezel {
    Proba dane;
    struct Wezel *nastepny;
} Wezel;

static void wyczysc_bufor(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

static void wczytaj_tekst(const char *komunikat, char *bufor, size_t rozmiar) {
    printf("%s", komunikat);
    if (fgets(bufor, (int)rozmiar, stdin)) {
        bufor[strcspn(bufor, "\n")] = '\0';
    }
}

void dodaj_probe(Wezel **glowa) {
    Wezel *nowy = calloc(1, sizeof(Wezel));
    if (!nowy) return;

    printf("Numer proby: ");
    scanf("%d", &nowy->dane.numer_proby);
    wyczysc_bufor();
    wczytaj_tekst("Lazik: ", nowy->dane.nazwa_lazika, sizeof(nowy->dane.nazwa_lazika));
    wczytaj_tekst("Odcinek: ", nowy->dane.nazwa_odcinka_testowego, sizeof(nowy->dane.nazwa_odcinka_testowego));

    if (!*glowa) {
        *glowa = nowy;
    } else {
        Wezel *obecny = *glowa;
        while (obecny->nastepny) obecny = obecny->nastepny;
        obecny->nastepny = nowy;
    }
}

void wyswietl_dziennik(const Wezel *glowa) {
    if (!glowa) {
        printf("Brak prob.\n");
        return;
    }
    for (const Wezel *w = glowa; w; w = w->nastepny) {
        const Proba *p = &w->dane;
        printf("%d | %s | %s | %d/%d\n",
               p->numer_proby, p->nazwa_lazika, p->nazwa_odcinka_testowego,
               p->liczba_zapisanych_pomiarow, p->pojemnosc_tablicy);
    }
}

void zwolnij_dziennik(Wezel *glowa) {
    while (glowa) {
        Wezel *nastepny = glowa->nastepny;
        free(glowa->dane.pomiary);
        free(glowa);
        glowa = nastepny;
    }
}

int main(void) {
    Wezel *dziennik = NULL;
    int wybor = -1;

    while (wybor != 0) {
        printf("\n--MENU--\n");
        printf("1.Dodaj probe\n");
        printf("2.Wyswietl dziennik\n");
        printf("0.Wyjdz\n");
        printf("Wybor:");
        if (scanf("%d", &wybor) != 1) {
            wyczysc_bufor();
            continue;
        }
        wyczysc_bufor();

        if (wybor == 1) dodaj_probe(&dziennik);
        else if (wybor == 2) wyswietl_dziennik(dziennik);
    }

    zwolnij_dziennik(dziennik);
    return 0;
}
