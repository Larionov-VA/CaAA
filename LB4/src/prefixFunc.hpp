#include <string>
#include <vector>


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
