// La Shauna Nichols on 1/11/2026 - CTU CS627 IP1

#include "ArrayReverser.h"
#include "Plotter.h"
#include <iostream>
#include <iomanip>
#include <fstream>

void showDemo() {
    std::cout << "\n";
    std::cout << "==========================================\n";
    std::cout << "  PART 1: ALGORITHM DEMONSTRATION\n";
    std::cout << "==========================================\n\n";

    // Example: [1,2,3,4,5] -> [5,4,3,2,1]
    std::vector<int> sample = {1, 2, 3, 4, 5};
    ArrayReverser demo(sample);

    std::cout << "Standard swap:\n";
    demo.print("  Before");
    demo.reverse();
    demo.print("  After ");
    std::cout << "  Swaps: " << demo.getSwapCount() << "\n\n";

    std::cout << "XOR swap (no temp variable):\n";
    demo.setData({10, 20, 30, 40, 50, 60});
    demo.print("  Before");
    demo.reverseXOR();
    demo.print("  After ");
    std::cout << "  Swaps: " << demo.getSwapCount() << "\n";
}

void runBenchmarksAndPlot() {
    std::cout << "\n";
    std::cout << "==========================================\n";
    std::cout << "  PART 3: RUNTIME BENCHMARKS\n";
    std::cout << "==========================================\n\n";

    // Sizes from assignment: 500, 1500, 2500 plus extras
    std::vector<int> sizes = {500, 1000, 1500, 2000, 2500, 5000, 7500, 10000};
    int trials = 500;

    std::cout << "Running " << trials << " trials per size...\n\n";

    std::cout << std::setw(10) << "Size (n)"
              << std::setw(16) << "Time (us)"
              << std::setw(10) << "Swaps\n";
    std::cout << std::string(36, '-') << "\n";

    // Create plotter
    Plotter plot(60, 18);
    plot.setTitle("Runtime T(n) vs Input Size n");
    plot.setXLabel("n");
    plot.setYLabel("T(n) us");

    // Save CSV too
    std::ofstream csv("runtime_data.csv");
    csv << "n,time_us,swaps\n";

    for (int n : sizes) {
        double time = timeReversal(n, trials);
        int swaps = n / 2;

        plot.addPoint(n, time);
        csv << n << "," << std::fixed << std::setprecision(3) << time << "," << swaps << "\n";

        std::cout << std::setw(10) << n
                  << std::setw(16) << std::fixed << std::setprecision(3) << time
                  << std::setw(10) << swaps << "\n";
    }
    csv.close();

    std::cout << "\nData saved to: runtime_data.csv\n";

    // Display the ASCII plot
    std::cout << "\n";
    std::cout << "==========================================\n";
    std::cout << "  CARTESIAN PLANE PLOT\n";
    std::cout << "==========================================\n";

    plot.display();
    plot.showRegression();
}

void printSummary() {
    std::cout << "==========================================\n";
    std::cout << "  FINAL SUMMARY\n";
    std::cout << "==========================================\n\n";
    std::cout << "  Algorithm:        Two-pointer in-place swap\n";
    std::cout << "  Time Complexity:  T(n) = 3n + 3 -> O(n)\n";
    std::cout << "  Space Complexity: O(1) auxiliary\n";
    std::cout << "  Mobile Ready:     Yes\n\n";
}

int main() {
    std::cout << "\n";
    std::cout << "**********************************************\n";
    std::cout << "*  INPLACE ARRAY REVERSAL ALGORITHM         *\n";
    std::cout << "*  Mobile Audio App                 *\n";
    std::cout << "**********************************************\n";

    showDemo();
    explainComplexity();
    runBenchmarksAndPlot();
    printSummary();

    return 0;
}