#include <iostream>
#include <string>

int main() {

std::cout << "=== vault v0.1 ===" << '\n';

std::string username;
std::string password;

std::cout << "Username: ";
std::getline(std::cin, username);
std::cout << "Password: ";
std::getline(std::cin, password);

const std::size_t plength = password.size();
const std::size_t kMinLength = 8;
const std::size_t kGoodLength = 12;

if (password.empty()) {
    std::cout << "No password entered" << '\n';
}
else if (password == "123456" || password == "password") {
    std::cout << "Rejected: too common" << '\n';
}
else if (password == username) {
    std::cout << "Rejected: same as username" << '\n';
}
else if (plength < kMinLength) {
    std::cout << "Length " << plength << ": too short" << '\n';
}
else if (plength < kGoodLength) {
    std::cout << "Length " << plength << ": OK" << '\n';
}
else {
    std::cout << "Length " << plength << ": good" << '\n';
}
return 0;
}