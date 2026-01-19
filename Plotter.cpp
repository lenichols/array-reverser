//
// La Shauna Nichols on 1/11/26 - CTU CS627 IP1
// Draw a Cartesian plane using ASCII characters - Decided on no plugins

#include "Plotter.h"
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <cmath>

Plotter::Plotter(int w, int h)
    : width(w), height(h), title("Plot"), xLabel("X"), yLabel("Y") {
}

void Plotter::addPoint(double x, double y) {
    points.push_back({x, y});
}

void Plotter::clear() {
    points.clear();
}

void Plotter::setTitle(const std::string& t) {
    title = t;
}

void Plotter::setXLabel(const std::string& label) {
    xLabel = label;
}

void Plotter::setYLabel(const std::string& label) {
    yLabel = label;
}

void Plotter::display() {
    if (points.empty()) {
        std::cout << "No data to plot!\n";
        return;
    }

    // Find data range
    double minX = points[0].first, maxX = points[0].first;
    double minY = points[0].second, maxY = points[0].second;

    for (const auto& p : points) {
        minX = std::min(minX, p.first);
        maxX = std::max(maxX, p.first);
        minY = std::min(minY, p.second);
        maxY = std::max(maxY, p.second);
    }

    // Add padding and start Y at 0
    minY = 0;
    maxY *= 1.1;

    // Create grid
    std::vector<std::string> grid(height, std::string(width, ' '));

    // Axes
    for (int y = 0; y < height; y++) {
        grid[y][0] = '|';
    }
    for (int x = 0; x < width; x++) {
        grid[height - 1][x] = '-';
    }
    grid[height - 1][0] = '+';

    // Plot the points
    for (const auto& p : points) {
        int px = 1 + (int)((p.first - minX) / (maxX - minX) * (width - 2));
        int py = height - 2 - (int)((p.second - minY) / (maxY - minY) * (height - 2));

        px = std::max(1, std::min(width - 1, px));
        py = std::max(0, std::min(height - 2, py));

        grid[py][px] = '*';
    }

    // Print title
    std::cout << "\n";
    int pad = (width - title.length()) / 2 + 8;
    std::cout << std::string(pad, ' ') << title << "\n\n";

    // Print Y label and grid
    std::cout << "  " << yLabel << "\n";
    std::cout << "    ^\n";

    for (int y = 0; y < height; y++) {
        // Y-axis labels
        if (y == 0) {
            std::cout << std::setw(6) << std::fixed << std::setprecision(1) << maxY << " ";
        } else if (y == height / 2) {
            std::cout << std::setw(6) << std::fixed << std::setprecision(1) << (maxY / 2) << " ";
        } else if (y == height - 1) {
            std::cout << std::setw(6) << std::fixed << std::setprecision(1) << minY << " ";
        } else {
            std::cout << "       ";
        }

        std::cout << grid[y] << "\n";
    }

    // X-axis labels
    std::cout << "       ";
    std::cout << std::setw(1) << (int)minX;
    int midPos = width / 2 - 4;
    std::cout << std::string(midPos, ' ');
    std::cout << std::setw(6) << (int)((minX + maxX) / 2);
    std::cout << std::string(midPos - 2, ' ');
    std::cout << std::setw(6) << (int)maxX << "\n";

    // X label
    std::cout << std::string(width / 2, ' ') << xLabel << " -->\n\n";

    // Legend
    std::cout << "       Legend: * = data point\n\n";
}

void Plotter::showRegression() {
    if (points.size() < 2) return;

    // Calculate linear regression: y = mx + b
    double sumX = 0, sumY = 0, sumXY = 0, sumX2 = 0;
    int n = points.size();

    for (const auto& p : points) {
        sumX += p.first;
        sumY += p.second;
        sumXY += p.first * p.second;
        sumX2 += p.first * p.first;
    }

    double slope = (n * sumXY - sumX * sumY) / (n * sumX2 - sumX * sumX);
    double intercept = (sumY - slope * sumX) / n;

    // Calculate R-squared
    double meanY = sumY / n;
    double ssTotal = 0, ssResid = 0;

    for (const auto& p : points) {
        ssTotal += (p.second - meanY) * (p.second - meanY);
        double predicted = slope * p.first + intercept;
        ssResid += (p.second - predicted) * (p.second - predicted);
    }

    double rSquared = 1.0 - (ssResid / ssTotal);

    std::cout << "  Linear Regression Analysis (Could be wrong - check):\n";
    std::cout << "  ---------------------------\n";
    std::cout << "  Best fit: T(n) = " << std::fixed << std::setprecision(6)
              << slope << " * n + " << std::setprecision(3) << intercept << "\n";
    std::cout << "  R-squared: " << std::setprecision(4) << rSquared << "\n";

    if (rSquared > 0.95) {
        std::cout << "  Interpretation: Excellent linear fit - confirms O(n)\n\n";
    } else if (rSquared > 0.90) {
        std::cout << "  Interpretation: Good linear fit - supports O(n)\n\n";
    } else {
        std::cout << "  Interpretation: Some variance in measurements\n\n";
    }
}