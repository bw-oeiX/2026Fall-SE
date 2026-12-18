// Isolated fuzzing demonstration, excluded from the released application.
#include <cstdlib>
#include <iostream>
#include <string>

int main() {
    std::string input;
    std::getline(std::cin, input);
    if (input == "NULL") {
        std::abort();  // Intentional crash for reproduction.
    }
    return 0;
}
