#include "realisation.h"

#include <numeric>
#include <stdexcept>

long long factorial(int n)
{
    long long result = 1;
    for (int i = 2; i <= n; ++i)
    {
        result *= i;
    }
    return result;
}

long long getNumber(const std::vector<int> &values)
{
    if (values.empty() || values.size() > 20)
    {
        throw std::invalid_argument("Size must be between 1 and 20.");
    }
    const int size = static_cast<int>(values.size());
    bool used[21] = {};
    for (int value : values)
    {
        if (value < 1 || value > size || used[value])
        {
            throw std::invalid_argument("Use each number from 1 to n exactly once.");
        }
        used[value] = true;
    }

    long long number = 1;
    for (int i = 0; i < size; ++i)
    {
        int smaller = 0;
        for (int j = i + 1; j < size; ++j)
        {
            if (values[j] < values[i])
            {
                ++smaller;
            }
        }
        number += smaller * factorial(size - i - 1);
    }
    return number;
}

std::vector<int> getPermutation(int size, long long number)
{
    if (size < 1 || size > 20)
    {
        throw std::invalid_argument("Size must be between 1 and 20.");
    }
    if (number < 1 || number > factorial(size))
    {
        throw std::out_of_range("Number must be between 1 and n!.");
    }

    std::vector<int> available(size);
    std::iota(available.begin(), available.end(), 1);
    std::vector<int> result;
    result.reserve(size);
    --number;

    for (int remaining = size - 1; remaining >= 0; --remaining)
    {
        const long long blockSize = factorial(remaining);
        const int index = static_cast<int>(number / blockSize);
        number %= blockSize;
        result.push_back(available[index]);
        available.erase(available.begin() + index);
    }
    return result;
}
