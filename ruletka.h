#ifndef RULETKA_H
#define RULETKA_H

#include <stdbool.h>

typedef enum
{
    KOLOR_ZIELONY = 0,
    KOLOR_CZERWONY,
    KOLOR_CZARNY
} KolorRuletki;

typedef enum
{
    ZAKLAD_LICZBA = 1,  // konkretna liczba 0-36 (wypłata 35:1 -> zwrot 36x stawki)
    ZAKLAD_CZERWONE,    // czerwone (wypłata 1:1 -> zwrot 2x stawki)
    ZAKLAD_CZARNE,      // czarne (wypłata 1:1 -> zwrot 2x stawki)
    ZAKLAD_PARZYSTE,    // parzyste 1-36 (wypłata 1:1 -> zwrot 2x stawki)
    ZAKLAD_NIEPARZYSTE, // nieparzyste 1-36 (wypłata 1:1 -> zwrot 2x stawki)
    ZAKLAD_TUZIN_1,     // 1-12 (wypłata 2:1 -> zwrot 3x stawki)
    ZAKLAD_TUZIN_2,     // 13-24 (wypłata 2:1 -> zwrot 3x stawki)
    ZAKLAD_TUZIN_3      // 25-36 (wypłata 2:1 -> zwrot 3x stawki)
} TypZakladu;

typedef struct
{
    TypZakladu typ;
    int wybrana_liczba; // używane przy ZAKLAD_LICZBA (0..36)
    long stawka;
} Zaklad;

typedef struct
{
    char nazwa[32];
    long saldo;
    int rozegrane_rundy;
} Gracz;

// Osoba 1: logika gry
KolorRuletki pobierz_kolor_liczby(int liczba);
int zakrec_kolem(void);
long oblicz_wyplate(const Zaklad *zaklad, int wylosowana_liczba);

#endif
