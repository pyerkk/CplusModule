#pragma once      // для того, чтобы предотвратить множественные вставки
#include <string> // для работы с классом std::string
#include <unordered_map> // для работы с неупорядоченным отображением
#include <cctype>        // для toupper, tolower

const size_t MaxCodeLength{ 4 };
const std::string NotADigit{ "*" };

class Soundex
{
public:
    std::string encode(const std::string& word) const;
    std::string encodedDigit(char letter) const;
private:
    char lower(char c) const;
    std::string upperFront(const std::string& word) const;
    std::string head(const std::string& word) const;
    std::string tail(const std::string& word) const;
    std::string lastDigit(const std::string& encoding) const;
    std::string encodedDigits(const std::string& word) const;
    bool isComplete(const std::string& encoding) const;
    std::string zeroPad(const std::string& word) const;
};