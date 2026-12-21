#include <iostream>


int main () {

    char n = 3;
    int x = 3;

    switch (n) {
        case 1:
            std::cout << "one\n";
            break;
        case 2:
        case 3:
            std::cout << "two or three\n";
            break;
        default:
            std::cout << "other\n";
            break;
    }

    bool running = true;
    while (running) {
        switch (x) {
            case 1:
                std::cout << "one\n";
                break;
            case 2:
                std::cout << "two\n";
                break;
            case 3:
                running = false; //how to break out of switch and while loop
                std::cout << "three\n";
                break;
            case 4: {
                int m = 4; //if you want to declare a variable in a case, you need to put it in a block
                std::cout << m;
                break;
            }
            default:
                std::cout << "other\n";
                break;
        }
    }

    char c = 'a';
    switch (c) {
        case 'a':
        case 'e':
        case 'i':
        case 'o':
        case 'u':
            std::cout << "vowel\n";
            break;
        default:
            std::cout << "consonant\n";
            break;
    }

    return 0;
}
