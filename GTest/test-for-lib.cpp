#include <gtest/gtest.h>
#include "../modules-for-test/soundex.h"

// класс-приспособление (fixture) для использования в нескольких тестах
class SoundexEncoding: public testing::Test
{
public:
    Soundex soundex;
};

TEST_F(SoundexEncoding, RetainsSoleLetterOfOneLetterWord)
{
    auto encoded{ soundex.encode("A") };
    EXPECT_EQ(encoded, "A000");
}

TEST_F(SoundexEncoding, PadsWithZerosToEnsureTreeDigits)
{
    auto encoded{ soundex.encode("I") };
    EXPECT_EQ(encoded, "I000");
}

// замена согласных соответствующими цифрами
TEST_F(SoundexEncoding, ReplacesConsonantsWithAppropriateDigits)
{
    EXPECT_EQ(soundex.encode("Ab"), "A100");
    EXPECT_EQ(soundex.encode("Ac"), "A200");
    EXPECT_EQ(soundex.encode("Ad"), "A300");
    EXPECT_EQ(soundex.encode("Ax"), "A200");
}

// исключение неалфавитных символов
TEST_F(SoundexEncoding, IgnoresNonAlphabetics)
{
    EXPECT_EQ(soundex.encode("A#"), "A000");
}

// замена множества согласных цифрами
TEST_F(SoundexEncoding, ReplacesMultipleConsonantsWithDigits)
{
    EXPECT_EQ(soundex.encode("Acdl"), "A234");
}

// ограничение длины четырьмя символами
TEST_F(SoundexEncoding, LimitsLengthToFourCharacters)
{
    EXPECT_EQ(soundex.encode("Dcdlb").length(), 4);
}

// откидывание (игнорирование) гласных букв
TEST_F(SoundexEncoding, IgnoresVowelLikeLetters)
{
    EXPECT_EQ(soundex.encode("Baeiouhycdl"), "B234");
}

// объединение рядом стоящих одинаковых цифр
TEST_F(SoundexEncoding, CombinesDuplicateEncodings)
{
    EXPECT_EQ(soundex.encodedDigit('b'), soundex.encodedDigit('f'));
    EXPECT_EQ(soundex.encodedDigit('c'), soundex.encodedDigit('g'));
    EXPECT_EQ(soundex.encodedDigit('d'), soundex.encodedDigit('t'));
    EXPECT_EQ(soundex.encode("Abfcgdt"), "A123");
}

TEST_F(SoundexEncoding, UppercasesFirstLetter)
{
    EXPECT_EQ(soundex.encode("abcd").front(), 'A');
}

//
TEST_F(SoundexEncoding, IgnoresCaseWhenEncodingConsonants)
{
    EXPECT_EQ(soundex.encode("BCDL"), soundex.encode("Bcdl"));
}

//
TEST_F(SoundexEncoding, CombinesDuplicateCodeWhen2ndLetterDupLicateslst)
{
    EXPECT_EQ(soundex.encode("Bbcd"), "B230");
}