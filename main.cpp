#include <iostream>
#include <string>
#include <cctype>

 const std::size_t kMinLength = 8;
const std::size_t kGoodLength = 12;
const std::size_t kGreatLength = 16;

struct CharStats {
    std::size_t length = 0;
    int lower = 0;
    int upper = 0;
    int digits = 0;
    int symbols = 0;
};

bool is_common(const std::string& password);
//password or 123456
CharStats analyze(const std::string& pw);
//count each kind of character
int score(const CharStats& s);
//rates 0 to 7
std::string label(const CharStats& s);
//very week ... very strong

int main() {

    std::cout << "=== vault v0.2 ===" << '\n';
    std::string username;
    std::string password;

    std::cout << "Username: ";
    std::getline(std::cin, username);
    std::cout << "Password (Enter to quit): ";
    while (std::getline(std::cin, password) && !password.empty()) {
        //Length: 11  lower: 6  upper: 1  digits: 3  symbols: 1 - Score: 5/7 (Fair)

        if (is_common(password)) {
            std::cout << "Rejected: too common" << '\n';
        } else if (password == username) {
            std:: cout << "Rejected: same as username\n";
        } else {
            const CharStats stats = analyze(password);

            std::cout << "Length: " << stats.length << ' ';
            std::cout << " lower: " << stats.lower << ' ';
            std::cout << " upper: " << stats.upper << ' ';
            std::cout << " digits: " << stats.digits << ' ';
            std::cout << " symbols: " << stats.symbols << '\n';
            std::cout << "Score: " << score(stats) << "/7 ";
            std::cout << "(" << label(stats) << ")" << '\n';
        }
    
        std::cout << "Password (Enter to quit): ";
    }
    std::cout << "Bye." << '\n';

    return 0;
}


bool is_common(const std::string& password) {
    if (password == "123456" || password == "password") {
        return true;
    }
    return false;
}

CharStats analyze(const std::string& pw) {
    CharStats s;
    s.length = pw.size();

    for (std::size_t i = 0; i < pw.size(); ++i) {
        if (std::islower(static_cast<unsigned char>(pw[i]))) {
            ++s.lower;
        } else if (std::isupper(static_cast<unsigned char>(pw[i]))) {
            ++s.upper;
        } else if (std::isdigit(static_cast<unsigned char>(pw[i]))) {
            ++s.digits;
        } else if (!std::isalnum(static_cast<unsigned char>(pw[i]))) {
            ++s.symbols;
        }
    }
    return s;
}

int score(const CharStats& s) {
    int totalScore = 0;

    if (s.length >= kMinLength) {
        ++totalScore;
        if (s.length >= kGoodLength) {
            ++totalScore;
            if (s.length >= kGreatLength) {
                ++totalScore;
            }
        }
    }
    if (s.lower >= 1) 
        ++totalScore;
    if (s.upper >= 1)
        ++totalScore;
    if (s.digits >= 1)
        ++totalScore;
    if (s.symbols >= 1)
        ++totalScore;

    return totalScore;
 }

std::string label(const CharStats& s) {

    if (s.length < kMinLength)
        return "Very weak";
    
    int total = score(s);
    if (total <=2) {
        return "Very weak";
    } else if (total <= 4) {
        return "Weak";
    } else if (total <= 5) {
        return "Fair";
    } else if (total <= 6) {
        return "Strong";
    } else {
        return "Very strong";
    }
}
