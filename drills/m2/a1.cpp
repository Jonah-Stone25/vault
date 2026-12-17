#include <iostream>

int main() {

int n = 10;

while (n > 0) {
    --n;
    for (int i = 0; i < 3; ++i) {
        std::cout << i;
    }
    n -= 3;
}
std::cout << n;

std::string line;
while (std::getline(std::cin, line) && !line.empty()) {
    std::cout << line.size() << '\n';
}



}
