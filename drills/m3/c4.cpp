#include <random>
#include <iostream>
#include <vector>
#include <algorithm>

int main () {

    //rand() % n - weak, global, and biased - avoid

    std::random_device rd;  //random from os, will use this

    std::uniform_int_distribution<int> die(1, 6);

    std::mt19937 gen(45); //generator seeded once, faster, not secure
    std::mt19937 gen2(45);
    int roll = die(gen);
    int roll2 = die(gen2);
    std::cout << roll << roll2 << '\n'; //print same thing

    std::vector pool{1, 2, 3}; //the pool can never be empty
    std::uniform_int_distribution<std::size_t> dist(0, pool.size() - 1); // -1 to remove null ends
    //pool[dist(rd)];

    std::string s = "abcdef";

        for (int i = 0; i < 3; ++i) {
            std::shuffle(s.begin(), s.end(), rd);
            std::cout << s << '\n';
        }

    return 0;
}
