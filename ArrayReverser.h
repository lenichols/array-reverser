// La Shauna Nichols on 1/11/26 - CTU CS627 IP1
// In-place array reverse for mobile audio app

#ifndef ARRAY_REVERSER_H
#define ARRAY_REVERSER_H

#include <vector>
#include <string>

class ArrayReverser {
private:
    std::vector<int> data;
    int swapCount;

public:
    ArrayReverser(std::vector<int> input);

    // Two-pointer reversal with temp variable
    void reverse();

    // XOR swap method - no temp needed
    void reverseXOR();

    std::vector<int> getData() const;
    int getSwapCount() const;
    void setData(std::vector<int> input);
    void print(const std::string& label) const;
};

// Times a reversal returns microseconds
double timeReversal(int arraySize, int iterations);

// print complexity analysis
void explainComplexity();

#endif
