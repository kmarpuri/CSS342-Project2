#include <iostream>
using namespace std;

// Catalan Method
int Catalan(int n) {
    if (n < 0) {
        return 0;
    }
    if (n <= 1) {
        return 1;
    }
    if (n >= 20) {
        return -1;
    }
    int value = 0;
    for (int i = 0; i < n; i++) {
        value += Catalan(i) * Catalan(n - i - 1);
    }
    return value;
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: catalan n\n";
        return 1;
    }
    int n = std::atoi(argv[1]);
    if (n < 0) {
        std::cerr << "n must be non-negative\n";
        return 1;
    }
    if (n >= 20) {
        std::cerr << "n must be less than 20\n";
        return 1;
    }
    std::cout << Catalan(n) << "\n";
    return 0;
}

