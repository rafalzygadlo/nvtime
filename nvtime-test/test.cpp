#include "pch.h"

#include "pch.h"
#include "../nvtime/src/nvtime.h"

// 1. Testujemy lata przestępne (Podstawa logiki)
TEST(NvTimeTest, CzyRokJestPrzestepny) {
    // 2015 nie jest (start systemu)
    EXPECT_FALSE(is_leap(2015));

    // 2016 jest (podzielny przez 4)
    EXPECT_TRUE(is_leap(2016));

    // 2000 był (podzielny przez 400)
    EXPECT_TRUE(is_leap(2000));

    // 2100 nie będzie (podzielny przez 100, ale nie 400)
    EXPECT_FALSE(is_leap(2100));
}

// 2. Testujemy Start Epoki (2015-01-01) -> Powinno dać 0
TEST(NvTimeTest, StartEpokiToZero) {
    // Format z Twojego kodu: DDxMMxYYYY (indeksy 2 i 5 są pomijane)
    uint8_t date[] = "01-01-2015";

    // Oczekujemy 0 sekund
    uint32_t result = nvtimestamp(date);
    EXPECT_EQ(result, 0);
}

// 3. Testujemy 2 stycznia 2015 -> Powinno dać 86400 sekund (1 dzień)
TEST(NvTimeTest, JedenDzienPozniej) {
    uint8_t date[] = "02-01-2015";

    uint32_t result = nvtimestamp(date);
    EXPECT_EQ(result, 86400); // 24h * 60m * 60s
}

// 4. Testujemy przejście roku (31.12.2015 -> 01.01.2016)
TEST(NvTimeTest, KoniecRoku) {

    uint8_t date[] = "01-01-2016";
    uint32_t result = nvtimestamp(date);

    // 365 dni * 86400
    EXPECT_EQ(result, 365 * 86400);
}

// 5. Testujemy "Dzień przestępny" (29 lutego 2016)
TEST(NvTimeTest, DzienPrzestepnyIstnieje) {
    uint8_t date[] = "29-02-2016";

    // Obliczamy ręcznie ile to powinno być
    // 365 dni (2015) + 31 dni (styczeń 2016) + 28 dni (do 29 lutego)
    // Pamiętaj: Twój kod liczy D-1, więc dla 29.02 dodaje 28 pełnych dni
    uint32_t expected_days = 365 + 31 + 28;

    EXPECT_EQ(nvtimestamp(date), expected_days * 86400);
}

#ifdef WITH_TIME
// 6. Testujemy pełną datę z godziną
TEST(NvTimeTest, DataZGodzina) {
    // 01-01-2015 godzina 01:01:01
    uint8_t date[] = "01-01-2015";
    uint8_t time[] = "010101"; // HHMMSS

    uint32_t result = nvtimestamp(date, time);

    uint32_t expected = 3600 + 60 + 1; // 1h + 1min + 1sek
    EXPECT_EQ(result, expected);
}
#endif

// 7. Test odwrotny: Timestamp -> Data -> Timestamp
// To jest tzw. Round-Trip Test. Bardzo potężne narzędzie.
TEST(NvTimeTest, KonwersjaWObieStrony) {
    uint32_t input_ts = 123456789; // Jakaś losowa liczba sekund

    nvtime_t decoded;
    nvdatetime(input_ts, &decoded); // Dekodujemy do struktury

    // Teraz musimy to złożyć z powrotem do stringa, żeby użyć Twojej funkcji nvtimestamp
    // Ale możemy też użyć tej wersji funkcji nvtimestamp(Y, M, D), którą masz w kodzie!

    uint32_t output_ts = nvtimestamp(decoded.Y, decoded.M, decoded.D);

    // Uwaga: nvtimestamp(Y,M,D) zwraca tylko początek dnia, więc musimy dodać czas
    output_ts += (decoded.h * 3600) + (decoded.m * 60) + decoded.s;

    EXPECT_EQ(input_ts, output_ts);
}