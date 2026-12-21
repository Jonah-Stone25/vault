#include <iostream>
#include <string>

enum class Strength {VeryWeak, Weak, Fair, Strong, VeryStrong};
std::string to_string(Strength s);


int main () {

    std::cout << to_string(Strength::Strong) << '\n';

    return 0;
}

std::string to_string(Strength s) {
    switch (s) {
        case Strength::VeryWeak:
            return "Very weak";
        case Strength::Weak:
            return "Weak";
        case Strength::Fair:
            return "Fair";
        case Strength::Strong:
            return "Strong";
        case Strength::VeryStrong:
            return "Very strong";
    }
    return "unknown";
}
