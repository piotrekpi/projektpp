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

static Wezel *znajdz_probe(Wezel *glowa, int numer) {
    for (Wezel *w = glowa; w; w = w->nastepny) {
        if (w->dane.numer_proby == numer) return w;
    }
    return NULL;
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

void wyswietl_probe(const Proba *p) {
    printf("%d | %s | %s | %d/%d\n",
           p->numer_proby, p->nazwa_lazika, p->nazwa_odcinka_testowego,
           p->liczba_zapisanych_pomiarow, p->pojemnosc_tablicy);
    if (p->liczba_zapisanych_pomiarow > 0 && p->pomiary) {
        for (int i = 0; i < p->liczba_zapisanych_pomiarow; i++) {
            printf("%d%%%s", p->pomiary[i], (i + 1 < p->liczba_zapisanych_pomiarow) ? ", " : "\n");
        }
    }
}

void wyswietl_dziennik(const Wezel *glowa) {
    if (!glowa) {
        printf("Brak prob.\n");
        return;
    }
    for (const Wezel *w = glowa; w; w = w->nastepny) {
        wyswietl_probe(&w->dane);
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

void szukaj_proby(Wezel *glowa) {
    int numer;
    printf("Podaj numer proby: ");
    if (scanf("%d", &numer) != 1) {
        printf("Podaj numer.\n");
        wyczysc_bufor();
        return;
    }
    wyczysc_bufor();

    Wezel *w = znajdz_probe(glowa, numer);
    if (w) wyswietl_probe(&w->dane);
    else printf("Nie znaleziono takiego numeru proby!\n");
}

void zmien_nazwe(Wezel *glowa) {
    int numer, pole;
    printf("Podaj numer proby: ");
    if (scanf("%d", &numer) != 1) {
        wyczysc_bufor();
        return;
    }
    wyczysc_bufor();

    Wezel *w = znajdz_probe(glowa, numer);
    if (!w) {
        printf("Nie znaleziono proby!\n");
        return;
    }

    printf("1.lazika\n");
    printf("2.odcinka\n");
    if (scanf("%d", &pole) != 1) {
        wyczysc_bufor();
        return;
    }
    wyczysc_bufor();

    if (pole == 1) wczytaj_tekst("Nowa nazwa lazika: ", w->dane.nazwa_lazika, sizeof(w->dane.nazwa_lazika));
    else if (pole == 2) wczytaj_tekst("Nowa nazwa odcinka: ", w->dane.nazwa_odcinka_testowego, sizeof(w->dane.nazwa_odcinka_testowego));
}

void dopisz_pomiar(Wezel *glowa) {
    int numer, wartosc;
    printf("Podaj numer proby: ");
    if (scanf("%d", &numer) != 1) {
        wyczysc_bufor();
        return;
    }
    wyczysc_bufor();

    Wezel *w = znajdz_probe(glowa, numer);
    if (!w) {
        printf("Nie znaleziono proby!\n");
        return;
    }

    printf("Wartosc pomiaru: ");
    if (scanf("%d", &wartosc) != 1) {
        wyczysc_bufor();
        return;
    }
    wyczysc_bufor();

    Proba *p = &w->dane;
    if (p->liczba_zapisanych_pomiarow == p->pojemnosc_tablicy) {
        int nowa_poj = (p->pojemnosc_tablicy == 0) ? 4 : p->pojemnosc_tablicy * 2;
        int *nowa = realloc(p->pomiary, (size_t)nowa_poj * sizeof(int));
        if (!nowa) return;
        p->pomiary = nowa;
        p->pojemnosc_tablicy = nowa_poj;
    }
    p->pomiary[p->liczba_zapisanych_pomiarow++] = wartosc;
}

void usun_probe(Wezel **glowa) {
    int numer;
    printf("Podaj numer proby do usuniecia: ");
    if (scanf("%d", &numer) != 1) {
        wyczysc_bufor();
        return;
    }
    wyczysc_bufor();

    Wezel *poprzedni = NULL;
    Wezel *obecny = *glowa;
    while (obecny) {
        if (obecny->dane.numer_proby == numer) {
            if (poprzedni) poprzedni->nastepny = obecny->nastepny;
            else *glowa = obecny->nastepny;
            free(obecny->dane.pomiary);
            free(obecny);
            printf("Pomyslnie usunieto probe.");
            return;
        }
        poprzedni = obecny;
    }
    printf("Nie znaleziono proby!\n");
}

int main(void) {
    Wezel *dziennik = NULL;
    int wybor = -1;

    while (wybor != 0) {
        printf("\n--MENU--\n");
        printf("1.Dodaj probe\n");
        printf("2.Wyswietl dziennik\n");
        printf("3.Szukaj proby\n");
        printf("4.Zmien nazwe\n");
        printf("5.Dopisz pomiar\n");
        printf("6.Usun probe\n");
        printf("0.Wyjdz\n");
        printf("Wybor:");
        if (scanf("%d", &wybor) != 1) {
            wyczysc_bufor();
            continue;
        }
        wyczysc_bufor();

        if (wybor == 1) dodaj_probe(&dziennik);
        else if (wybor == 2) wyswietl_dziennik(dziennik);
        else if (wybor == 3) szukaj_proby(dziennik);
        else if (wybor == 4) zmien_nazwe(dziennik);
        else if (wybor == 5) dopisz_pomiar(dziennik);
        else if (wybor == 6) usun_probe(&dziennik);
    }

    zwolnij_dziennik(dziennik);
    return 0;
}
