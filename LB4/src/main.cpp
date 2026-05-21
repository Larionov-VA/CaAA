#include <iostream>
#include <string>
#include <vector>

#define MAX_TEXT_LENGTH 8000000
#define MAX_PATTERN_LENGTH 100000
#define CYCLE_SHIFT 1


/*
Вычисление префикс-функции для строки.
Параметры:
    str — строка, для которой строится префикс-функция.
Возвращает:
    вектор pi, где pi[i] — длина наибольшего собственного префикса подстроки str[0..i],
    совпадающего с её суффиксом.
*/
std::vector<int> prefixFunc(std::string str) {
    size_t n = str.length();
    std::vector<int> pi(n, 0);
    for (size_t i = 1; i < n; ++i) {
        size_t j = pi[i - 1];
        while (j > 0 && str[j] != str[i])
            j = pi[j - 1];
        if (str[i] == str[j])
            j += 1;
        pi[i] = j;
    }
    return pi;
}


/*
Поиск образца P в тексте T алгоритмом Кнута–Морриса–Пратта.
Параметры:
    T — текст, в котором ищем.
    P — образец, который ищем.
Возвращает:
    вектор позиций начала всех вхождений P в T (пустой, если не найдено).
    В режиме CYCLE_SHIFT возвращается вектор с единственным первым вхождением.
*/
std::vector<int> KMP(std::string T, std::string P) {
    std::vector<int> inclusion{};
    inclusion.reserve(MAX_TEXT_LENGTH/MAX_PATTERN_LENGTH);

    std::vector<int> pi = prefixFunc(P);
    size_t indexInText = 0;
    size_t indexInPattern = 0;
    size_t textLength = T.length();
    size_t patternLength = P.length();
    while (indexInText < textLength) {
        if (T[indexInText] == P[indexInPattern]) {
            ++indexInText;
            ++indexInPattern;

            if (indexInPattern == patternLength) {
                inclusion.push_back(indexInText - indexInPattern);
                #if CYCLE_SHIFT
                    return inclusion;
                #endif
                indexInPattern = pi[indexInPattern - 1];
            }
        }
        else if (indexInPattern > 0) {
            indexInPattern = pi[indexInPattern - 1];
        }
        else {
            ++indexInText;
        }
    }
    return inclusion;
}


/*
Точка входа. Программа считывает образец P и текст T.
Если CYCLE_SHIFT == 1, ищет циклический сдвиг: T должно быть равно P по длине,
и T должно входить в строку P+P. Выводится индекс сдвига или -1.
Иначе выводит все позиции вхождений P в T через запятую или -1.
*/
int main() {
    std::string T;
    T.reserve(MAX_TEXT_LENGTH);
    std::string P;
    P.reserve(MAX_PATTERN_LENGTH);
    std::cin >> P >> T;
#if CYCLE_SHIFT
    if (T.length() != P.length()) {
        std::cout << "-1\n";
        return EXIT_SUCCESS;
    }
    std::vector<int> result = KMP(P + P, T);
    if (result.empty()) {
        std::cout << "-1\n";
    }
    else {
        std::cout << result[0] << "\n";
    }
#else
    std::vector<int> result = KMP(T, P);
    if (result.empty()) {
        std::cout << "-1\n";
    }
    else {
        for (size_t i = 0; i < result.size(); ++i) {
            std::cout << result[i];
            if (i != result.size() - 1) {
                std::cout << ',';
            }
        }
        std::cout << "\n";
    }
#endif

    return EXIT_SUCCESS;
}