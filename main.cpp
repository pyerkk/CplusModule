#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include "modules-for-test/soundex.h"

struct TestCase {
    std::string word;
    std::string expected;
};

void runAutoTests(const Soundex& s) {
    std::vector<TestCase> tests = {
        {"Robert", "R163"},
        {"Rupert", "R163"},
        {"Ashcraft", "A261"},
        {"Tymczak", "T522"},
        {"Pfister", "P236"},
        {"Honeyman", "H555"},
        {"Euler", "E460"}
    };

    std::cout << "\n--- RUNNING AUTO TESTS ---" << std::endl;
    int passed = 0;

    for (const auto& t : tests) {
        std::string result = s.encode(t.word);
        bool isOk = (result == t.expected);
        if (isOk) passed++;

        std::cout << std::left << std::setw(12) << t.word 
                  << " | Expected: " << t.expected 
                  << " | Result: " << result 
                  << (isOk ? " [ OK ]" : " [ FAIL! ]") << std::endl;
    }

    std::cout << "--- PASSED: " << passed << "/" << tests.size() << " ---\n" << std::endl;
}

int main() {
    Soundex s;
    runAutoTests(s);
    std::string input;
    std::cout << "=== Interactive Mode (type 'exit' to quit) ===" << std::endl;

    while (true) {
        std::cout << "Enter word: ";
        if (!(std::cin >> input) || input == "exit") break;

        std::cout << "Soundex: " << s.encode(input) << "\n" << std::endl;
    }

    return 0;
}
