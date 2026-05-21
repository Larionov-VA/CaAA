#include "./includes.hpp"
#include <cassert>



void preffixFuncTest() {
    std::vector<int> arr = {0,0,1,2};
    std::string str = "ABAB";
    std::vector<int> parr = {};

    auto printResLambda = [&](){
        std::cout << "Строка: ";
        for (char sym : str) {
            std::cout << sym;
        }
        std::cout << '\n';
        std::cout << "Ожидаемый вывод преффикс функции: [ ";
        for (int el : arr) {
            std::cout << el << ' ';
        }
        std::cout << "]\n";
        std::cout << "Вывод преффикс функции: [ ";
        for (int el : parr) {
            std::cout << el << ' ';
        }
        std::cout << "]\n";
    };

    parr = prefixFunc(str);
    printResLambda();
    assert(parr == arr);

    arr = {0,1,2,3,4,5};
    str = "aaaaaa";
    parr = prefixFunc(str);
    printResLambda();
    assert(parr == arr);

    arr = {0,0,0,1,2,3};
    str = "ABCABC";
    parr = prefixFunc(str);
    printResLambda();
    assert(parr == arr);

    arr = {0,0,1,2,3,4,0,1,2};
    str = "efefeftef";
    parr = prefixFunc(str);
    printResLambda();
    assert(parr == arr);

    arr = {0,0,1};
    str = "bab";
    parr = prefixFunc(str);
    printResLambda();
    assert(parr == arr);
}

int main() {
    std::cout << "ТЕСТ ПРЕФФИКС ФУНКЦИИ\n";
    preffixFuncTest();
    return EXIT_SUCCESS;
}