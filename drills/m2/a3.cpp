#include <iostream>
#include <string>
#include <cctype> //does not understand negative numbers

int main () {
    //work with <cctype> library
    std::string s = "ä";
    for (char c : s) {
        std::cout << static_cast<int>(c) << " vs "
        << static_cast<int>(static_cast<unsigned char>(c)) << '\n';
}


    1.  return !std::isalnum(static_cast<unsigned char>(c));
}