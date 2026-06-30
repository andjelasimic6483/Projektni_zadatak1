#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define _CRT_SECURE_NO_WARNINGS

#define MAX_DUZINA 50

// Struktura koja predstavlja jedan kontakt
typedef struct {
    char ime[MAX_DUZINA];
    char prezime[MAX_DUZINA];
    char telefon[20];
} Kontakt;

// Prototipovi funkcija
Kontakt* dodajKontakt(Kontakt* imenik, int* brojKontakata);
void prikaziSve(Kontakt* imenik, int brojKontakata);
void pretraziKontakt(Kontakt* imenik, int brojKontakata);
Kontakt* obrisiKontakt(Kontakt* imenik, int* brojKontakata);
void sacuvajUFajl(Kontakt* imenik, int brojKontakata);
Kontakt* ucitajIzFajla(int* brojKontakata);

int main() {
    Kontakt* imenik = NULL;
    int brojKontakata = 0;
    int izbor;

    // Pri pokretanju programa, ucitavamo prethodno sacuvane kontakte iz fajla
    imenik = ucitajIzFajla(&brojKontakata);

    do {
        printf("\n--- MINI TELEFONSKI IMENIK ---\n");
        printf("1. Dodaj kontakt\n");
        printf("2. Prikazi sve kontakte\n");
        printf("3. Pretrazi kontakt\n");
        printf("4. Obrisi kontakt\n");
        printf("5. Sacuvaj u fajl\n");
        printf("0. Izlaz\n");
        printf("Izaberite opciju: ");
        scanf("%d", &izbor);

        switch (izbor) {
        case 1:
            imenik = dodajKontakt(imenik, &brojKontakata);
            break;
        case 2:
            prikaziSve(imenik, brojKontakata);
            break;
        case 3:
            pretraziKontakt(imenik, brojKontakata);
            break;
        case 4:
            imenik = obrisiKontakt(imenik, &brojKontakata);
            break;
        case 5:
            sacuvajUFajl(imenik, brojKontakata);
            break;
        case 0:
            sacuvajUFajl(imenik, brojKontakata);
            printf("Izlazak iz programa...\n");
            break;
        default:
            printf("Nepostojeca opcija!\n");
        }
    } while (izbor != 0);

    // Oslobadjanje dinamicki alocirane memorije pre kraja programa
    free(imenik);
    return 0;
}

// Dodavanje novog kontakta - koristi realloc da prosiri niz za jedno mesto
Kontakt* dodajKontakt(Kontakt* imenik, int* brojKontakata) {
    // Prosirujemo dinamicki alocirani niz za jedan element
    Kontakt* noviImenik = (Kontakt*)realloc(imenik, (*brojKontakata + 1) * sizeof(Kontakt));

    if (noviImenik == NULL) {
        printf("Greska prilikom alokacije memorije!\n");
        return imenik; // vracamo stari niz, dodavanje nije uspelo
    }

    imenik = noviImenik;

    printf("Unesite ime: ");
    scanf("%s", imenik[*brojKontakata].ime);

    printf("Unesite prezime: ");
    scanf("%s", imenik[*brojKontakata].prezime);

    printf("Unesite telefon: ");
    scanf("%s", imenik[*brojKontakata].telefon);

    (*brojKontakata)++;

    printf("Kontakt uspesno dodat!\n");

    return imenik;
}

// Prikaz svih kontakata u imeniku
void prikaziSve(Kontakt* imenik, int brojKontakata) {
    if (brojKontakata == 0) {
        printf("Imenik je prazan.\n");
        return;
    }

    printf("\n--- LISTA KONTAKATA ---\n");
    for (int i = 0; i < brojKontakata; i++) {
        printf("%d. %s %s - %s\n", i + 1, imenik[i].ime, imenik[i].prezime, imenik[i].telefon);
    }
}

// Pretraga kontakta po imenu ili prezimenu
void pretraziKontakt(Kontakt* imenik, int brojKontakata) {
    char trazenoIme[MAX_DUZINA];
    int pronadjen = 0;

    printf("Unesite ime ili prezime za pretragu: ");
    scanf("%s", trazenoIme);

    for (int i = 0; i < brojKontakata; i++) {
        // strcmp poredi C stringove - vraca 0 ako su jednaki
        if (strcmp(imenik[i].ime, trazenoIme) == 0 || strcmp(imenik[i].prezime, trazenoIme) == 0) {
            printf("Pronadjen kontakt: %s %s - %s\n", imenik[i].ime, imenik[i].prezime, imenik[i].telefon);
            pronadjen = 1;
        }
    }

    if (!pronadjen) {
        printf("Kontakt nije pronadjen.\n");
    }
}

// Brisanje kontakta po imenu - pomera sve naredne elemente za jedno mesto unazad
Kontakt* obrisiKontakt(Kontakt* imenik, int* brojKontakata) {
    char trazenoIme[MAX_DUZINA];
    int indeks = -1;

    if (*brojKontakata == 0) {
        printf("Imenik je prazan, nema sta da se obrise.\n");
        return imenik;
    }

    printf("Unesite ime kontakta za brisanje: ");
    scanf("%s", trazenoIme);

    // Trazimo indeks kontakta koji zelimo da obrisemo
    for (int i = 0; i < *brojKontakata; i++) {
        if (strcmp(imenik[i].ime, trazenoIme) == 0) {
            indeks = i;
            break;
        }
    }

    if (indeks == -1) {
        printf("Kontakt nije pronadjen.\n");
        return imenik;
    }

    // Pomeramo sve elemente posle obrisanog za jedno mesto unazad
    for (int i = indeks; i < *brojKontakata - 1; i++) {
        imenik[i] = imenik[i + 1];
    }

    (*brojKontakata)--;

    // Smanjujemo dinamicki alocirani niz za jedno mesto
    Kontakt* noviImenik = (Kontakt*)realloc(imenik, (*brojKontakata) * sizeof(Kontakt));
    if (noviImenik != NULL || *brojKontakata == 0) {
        imenik = noviImenik;
    }

    printf("Kontakt uspesno obrisan.\n");

    return imenik;
}

// Cuvanje svih kontakata u tekstualni fajl
void sacuvajUFajl(Kontakt* imenik, int brojKontakata) {
    FILE* fajl = fopen("imenik.txt", "w");

    if (fajl == NULL) {
        printf("Greska pri otvaranju fajla za pisanje!\n");
        return;
    }

    for (int i = 0; i < brojKontakata; i++) {
        fprintf(fajl, "%s %s %s\n", imenik[i].ime, imenik[i].prezime, imenik[i].telefon);
    }

    fclose(fajl);
    printf("Imenik je sacuvan u fajl imenik.txt\n");
}

// Ucitavanje kontakata iz tekstualnog fajla u dinamicki alociran niz
Kontakt* ucitajIzFajla(int* brojKontakata) {
    FILE* fajl = fopen("imenik.txt", "r");
    Kontakt* imenik = NULL;
    *brojKontakata = 0;

    if (fajl == NULL) {
        // Fajl jos ne postoji - to je u redu, vracamo prazan imenik
        return NULL;
    }

    Kontakt privremeni;
    while (fscanf(fajl, "%s %s %s", privremeni.ime, privremeni.prezime, privremeni.telefon) == 3) {
        Kontakt* noviImenik = (Kontakt*)realloc(imenik, (*brojKontakata + 1) * sizeof(Kontakt));
        if (noviImenik == NULL) {
            printf("Greska prilikom alokacije memorije pri ucitavanju!\n");
            break;
        }
        imenik = noviImenik;
        imenik[*brojKontakata] = privremeni;
        (*brojKontakata)++;
    }

    fclose(fajl);
    return imenik;
}