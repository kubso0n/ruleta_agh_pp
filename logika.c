#include "ruletka.h"
#include <limits.h>
#include <stdlib.h>

static bool czy_czerwona(int liczba)
{
    // Standardowe czerwone pola w ruletce europejskiej (0-36)
    static const int czerwone_liczby[] = {
        1, 3, 5, 7, 9, 12, 14, 16, 18,
        19, 21, 23, 25, 27, 30, 32, 34, 36};
    const size_t liczba_elementow = sizeof(czerwone_liczby) / sizeof(czerwone_liczby[0]);

    for (size_t i = 0; i < liczba_elementow; ++i)
    {
        if (czerwone_liczby[i] == liczba)
        {
            return true;
        }
    }
    return false;
}

KolorRuletki pobierz_kolor_liczby(int liczba)
{
    if (liczba <= 0 || liczba > 36)
    {
        return KOLOR_ZIELONY;
    }
    return czy_czerwona(liczba) ? KOLOR_CZERWONY : KOLOR_CZARNY;
}

int zakrec_kolem(void)
{
    // Zakłada, że srand() zostało wywołane raz na początku programu w main.c
    return rand() % 37;
}

long oblicz_wyplate(const Zaklad *zaklad, int wylosowana_liczba)
{
    if (zaklad == NULL || zaklad->stawka <= 0 || wylosowana_liczba < 0 || wylosowana_liczba > 36)
    {
        return 0;
    }

    KolorRuletki wylosowany_kolor = pobierz_kolor_liczby(wylosowana_liczba);
    bool wygrana = false;
    long mnoznik_zwrotu = 0; // łączny mnożnik zwrotu (stawka + wygrana)

    switch (zaklad->typ)
    {
    case ZAKLAD_LICZBA:
        if (zaklad->wybrana_liczba >= 0 && zaklad->wybrana_liczba <= 36 &&
            zaklad->wybrana_liczba == wylosowana_liczba)
        {
            wygrana = true;
            mnoznik_zwrotu = 36; // wypłata 35:1 + zwrot stawki
        }
        break;

    case ZAKLAD_CZERWONE:
        if (wylosowany_kolor == KOLOR_CZERWONY)
        {
            wygrana = true;
            mnoznik_zwrotu = 2; // wypłata 1:1 + zwrot stawki
        }
        break;

    case ZAKLAD_CZARNE:
        if (wylosowany_kolor == KOLOR_CZARNY)
        {
            wygrana = true;
            mnoznik_zwrotu = 2;
        }
        break;

    case ZAKLAD_PARZYSTE:
        // W ruletce 0 nie jest traktowane jako parzyste
        if (wylosowana_liczba != 0 && (wylosowana_liczba % 2 == 0))
        {
            wygrana = true;
            mnoznik_zwrotu = 2;
        }
        break;

    case ZAKLAD_NIEPARZYSTE:
        if (wylosowana_liczba != 0 && (wylosowana_liczba % 2 != 0))
        {
            wygrana = true;
            mnoznik_zwrotu = 2;
        }
        break;

    case ZAKLAD_TUZIN_1:
        if (wylosowana_liczba >= 1 && wylosowana_liczba <= 12)
        {
            wygrana = true;
            mnoznik_zwrotu = 3; // wypłata 2:1 + zwrot stawki
        }
        break;

    case ZAKLAD_TUZIN_2:
        if (wylosowana_liczba >= 13 && wylosowana_liczba <= 24)
        {
            wygrana = true;
            mnoznik_zwrotu = 3;
        }
        break;

    case ZAKLAD_TUZIN_3:
        if (wylosowana_liczba >= 25 && wylosowana_liczba <= 36)
        {
            wygrana = true;
            mnoznik_zwrotu = 3;
        }
        break;

    default:
        wygrana = false;
        break;
    }

    if (!wygrana)
    {
        return 0;
    }

    // Zabezpieczenie przed przepełnieniem typu long
    if (mnoznik_zwrotu > 0 && zaklad->stawka > (LONG_MAX / mnoznik_zwrotu))
    {
        return zaklad->stawka;
    }

    return zaklad->stawka * mnoznik_zwrotu;
}
