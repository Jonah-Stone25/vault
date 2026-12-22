#include <iostream>
#include <vector>

double average(const std::vector<int>& v);

int main () {

    std::vector<int> scores;    //empty
    scores.push_back(5);        //add to end

    scores.push_back(7);
    std::cout << scores.size(); //2 in size_t

    std::cout << scores[0];     //5 unchecked
    std::cout << scores.at(1);  //7 checked

    std::vector<std::string> pools = {"abc", "123"};


    std::vector<int> a(3);
    std::vector<int> b{3};
    std::vector<int> c(3, 7);
    std::cout << a.size() << ' ' << b.size() << ' ' << c[2] << ' ' << a[0];
    std::cout << c[0] << '\n';

    std::vector<int> v{1, 2, 3};
//    for (int x : v) {         this is not allowed, no push_back during a search
//       if (x ==2) {           heap-use-after-free
//           v.push_back(4);
//      }
//    }

    std::vector<int> d;
    v.reserve(10);
    std::cout << d.size() << ' ' << (d.capacity() >= 10);

    std::cout << "Average of vector c: " << average(c) << '\n';

    return 0;
}

double average(const std::vector<int>& v) {
    if (v.empty()) {
        return 0.0;
    }
    int sum = 0;
    for (int x : v) {
        sum += x;
    }
    return static_cast<double>(sum) / static_cast<double>(v.size());
}
