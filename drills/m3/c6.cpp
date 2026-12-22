#include <string>
#include <iostream>

std::string mask(const std::string& s);

int main () {
    std::string stars(5, '*');      //"*****"
    std::string s = "password";
    s.substr(0, 4);         //'pass'- start at 0 take 4
    s.substr(4);            //'word'- from 4 to the end
    std::string all;
    all += "abc";   //append a string
    all += 'd';     //append one char

    std::string pw;
    std::getline(std::cin, pw);
    std::cout << "Password: " << mask(pw) << '\n';


    return 0;
}

std::string mask(const std::string& s) {
    if (s.empty()) {
        return "";
    }
    return s.substr(0, 1) + std::string(s.size() - 1, '*');
}//returns a copt of the string that only keeps the first character for masking when printing back password
