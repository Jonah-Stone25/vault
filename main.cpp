#include <iostream>
#include <string>

struct CharStats {
    std::size_t length = 0;
    int lower = 0;
    int upper = 0;
    int digits = 0;
    int symbols = 0;
};

bool is_Common(const std::string& password, const std::string& username);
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
    
        const std::size_t plength = password.size();
        const std::size_t kMinLength = 8;
        const std::size_t kGoodLength = 12;

        if (is_Common(password, username)) {
            std::cout << "Rejected: too common" << '\n';
        }

        std::cout << "Length: " << plength << ' ';
        std::cout << " lower: " << analyze(password).lower << ' ';
        std::cout << " upper: " << analyze(password).upper << ' ';
        std::cout << " digits: " << analyze(password).digits << ' ';
        std::cout << " symbols: " << analyze(password).symbols << '\n';
        std::cout << "Score: " << score(analyze(password)) << "/7 ";
        std::cout << "(" << label(analyze(password)) << ")" << '\n';
    
    std::cout << "Password (Enter to quit): ";
    }
    std::cout << "Bye." << '\n';

    return 0;
}


bool is_Common(const std::string& password, const std::string& username) {
    if (password == "123456" || password == "password" || password == username) {
        return true;
    }
    return false;
}

CharStats analyze(const std::string& pw) {
    CharStats s;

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
    CharStats score = s;
    int totalScore = 0;
    std::size_t oneScore = 8;
    std::size_t twoScore = 12;
    std::size_t threeScore = 16;

    if (score.length >= oneScore) {
        ++totalScore;
        if (score.length >= twoScore) {
            ++totalScore;
            if (score.length >= threeScore)
                ++totalScore;
        }
    }
    if (score.lower >= 1) 
        ++totalScore;
    if (score.upper >= 1)
        ++totalScore;
    if (score.digits >= 1)
        ++totalScore;
    if (score.symbols >= 1)
        ++totalScore;

    return totalScore;
 }

std::string label(const CharStats& s) {
    int totalScore = score(s);
    if (totalScore <= 2) {
        return "Very Weak";
    } else if (totalScore <= 4) {
        return "Weak";
    } else if (totalScore <= 5) {
        return "Fair";
    } else if (totalScore <= 6) {
        return "Strong";
    } else {
        return "Very Strong";
    }

return 0;
}