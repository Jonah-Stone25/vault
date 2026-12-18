#include <iostream>
#include <string>
#include <cctype>

int main () {

    std::string s = "abc";
    for (char c : s) {
        if (c == 'a')
            std::cout << c << '\n';
    }

    std::string name2;

    std::getline(std::cin, name2);
    for (char c : name2) {
        if (c == 'a')
            std::cout << c;
    }
    std::cout << '\n';

    int n = 0;
    for (char c : s) {
        if (c == 'a') {
            ++n;
        }
    }
    std::cout << "Number of 'a's in \"" << s << "\": " << n << '\n';
    
}