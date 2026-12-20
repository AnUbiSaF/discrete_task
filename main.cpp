#include "realisation.h"

#include <iostream>
#include <stdexcept>
#include <vector>

int main()
{
    int operation, n;
    std::cout << "1 - Permutation to number\n2 - Number to permutation\n";
    std::cout << "Choose operation: ";
    if (!(std::cin >> operation) || (operation != 1 && operation != 2)) {
        std::cerr << "Invalid operation.\n";
        return 1;
    }

    std::cout << "Enter n (1-20): ";
    if (!(std::cin >> n) || n < 1 || n > 20) {
        std::cerr << "Invalid size.\n";
        return 1;
    }

    try {
        if (operation == 1) {
            std::vector<int> permutation(n);
            std::cout << "Enter permutation: ";
            for (int& value : permutation) {
                if (!(std::cin >> value)) {
                    throw std::invalid_argument("Expected an integer.");
                }
            }
            std::cout << "Number: " << getNumber(permutation) << '\n';
        } else {
            long long number;
            std::cout << "Enter number: ";
            if (!(std::cin >> number)) {
                throw std::invalid_argument("Expected an integer.");
            }
            const std::vector<int> permutation = getPermutation(n, number);
            std::cout << "Permutation:";
            for (int value : permutation) {
                std::cout << ' ' << value;
            }
            std::cout << '\n';
        }
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
