//
// La Shauna Nichols on 1/11/26 - CTU CS627 IP1
// In-place reversal implementation

#include "ArrayReverser.h"
#include <iostream>
#include <chrono>
#include <random>

ArrayReverser::ArrayReverser(std::vector<int> input)
    : data(input), swapCount(0) {
}

void ArrayReverser::reverse() {
    int left = 0;
    int right = data.size() - 1;
    swapCount = 0;

    // Swap from both ends until indices meet in the middle
    while (left < right) {
        int hold = data[left];
        data[left] = data[right];
        data[right] = hold;

        swapCount++;
        left++;
        right--;
    }
}

void ArrayReverser::reverseXOR() {
    int left = 0;
    int right = data.size() - 1;
    swapCount = 0;

    // XOR trick - no temp variable needed
    while (left < right) {
        data[left] ^= data[right];
        data[right] ^= data[left];
        data[left] ^= data[right];

        swapCount++;
        left++;
        right--;
    }
}

std::vector<int> ArrayReverser::getData() const {
    return data;
}

int ArrayReverser::getSwapCount() const {
    return swapCount;
}

void ArrayReverser::setData(std::vector<int> input) {
    data = input;
    swapCount = 0;
}

void ArrayReverser::print(const std::string& label) const {
    std::cout << label << ": {";
    for (size_t i = 0; i < data.size(); i++) {
        std::cout << data[i];
        if (i < data.size() - 1) std::cout << ", ";
    }
    std::cout << "}\n";
}

double timeReversal(int arraySize, int iterations) {
    std::vector<int> testData(arraySize);
    std::mt19937 rng(42);
    for (int i = 0; i < arraySize; i++) {
        testData[i] = rng() % 10000;
    }

    double totalMicroseconds = 0.0;

    for (int iter = 0; iter < iterations; iter++) {
        ArrayReverser reverser(testData);

        auto start = std::chrono::steady_clock::now();
        reverser.reverse();
        auto end = std::chrono::steady_clock::now();

        auto elapsed = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start);
        totalMicroseconds += elapsed.count() / 1000.0;
    }

    return totalMicroseconds / iterations;
}

void explainComplexity() {
    std::cout << "\n";
    std::cout << "==========================================\n";
    std::cout << "  PART 2: COMPLEXITY ANALYSIS\n";
    std::cout << "==========================================\n\n";

    std::cout << "TIME COMPLEXITY\n";
    std::cout << "---------------\n";
    std::cout << "Counting operations:\n\n";
    std::cout << "  int left = 0              -> 1\n";
    std::cout << "  int right = size - 1      -> 1\n";
    std::cout << "  while (left < right)      -> n/2 + 1\n";
    std::cout << "  swap (3 assignments)      -> 3 * n/2\n";
    std::cout << "  left++, right--           -> 2 * n/2\n\n";

    std::cout << "Total: T(n) = 2 + (n/2 + 1) + 3(n/2) + 2(n/2)\n";
    std::cout << "           = 3 + 3n\n\n";
    std::cout << "Result: T(n) = 3n + 3 -> O(n) LINEAR\n\n";

    std::cout << "SPACE COMPLEXITY\n";
    std::cout << "----------------\n";
    std::cout << "Est Memory used:\n\n";
    std::cout << "  Input array:    n locations\n";
    std::cout << "  left index:     1 location\n";
    std::cout << "  right index:    1 location\n";
    std::cout << "  hold (temp):    1 location\n";
    std::cout << "  --------------------------\n";
    std::cout << "  Total:          n + 3 locations\n\n";
    std::cout << "Auxiliary space: O(1) CONSTANT\n\n";
}