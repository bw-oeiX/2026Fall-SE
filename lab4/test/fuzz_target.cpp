#include "app.hpp"

#include <iostream>
#include <string>

int main() {
    std::string candidate;
    while (std::getline(std::cin, candidate)) {
        try {
            ticket::parse_beijing_time(candidate);
        } catch (const ticket::BusinessError&) {
            // Invalid dates are an expected input outcome.
        }
    }
    return 0;
}
