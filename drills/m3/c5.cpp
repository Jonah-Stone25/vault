#include <string>
#include <iostream>


bool parse_size(const std::string& text, std::size_t& out);

bool parse_yes_no(const std::string& text, bool& out);

int main () {

    std::string password;
    std::string yn;
    std::size_t out = 0;
    bool out2;

    std::cout << "Enter new password: ";
    std::getline(std::cin, password);
    if (parse_size(password, out) == 1) {
        std::cout << "Good Password: " << out << '\n';
    }

    std::cout << "Answer yes or no (y/n): ";
    std::getline(std::cin, yn);
    if (parse_yes_no(yn, out2) == 1) {
        std::cout << "Your response: " << out2 << '\n';
    }

    return 0;
}

bool parse_size(const std::string& text, std::size_t& out) {
    if (text.empty() || text.size() > 3) {
        return false;   //guard clause, avoid overflow and empty
    }
    std::size_t value = 0;
    for (char c : text) {
        if (!std::isdigit(static_cast<unsigned char>(c))) {
            return false;
        }
        value = value * 10 + static_cast<std::size_t>(c - '0');
    } //need static cast or c - 0 gets promoted to int
    out = value; //REFERENCE PARAM (out-paramteter)
    return true;
}

bool parse_yes_no(const std::string& text, bool& out) {
    if (text == "y" || text == "Y") {
        out = true;
        return true;
    }
    if (text == "n" || text == "N") {
        out = false;
        return true;
    }
    return false;
}
