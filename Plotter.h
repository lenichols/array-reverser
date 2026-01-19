//
// La Shauna Nichols on 1/11/26 - CTU CS627 IP1
#ifndef PLOTTER_H
#define PLOTTER_H

#include <vector>
#include <string>
#include <utility>

class Plotter {
private:
    int width;
    int height;
    std::vector<std::pair<double, double>> points;
    std::string title;
    std::string xLabel;
    std::string yLabel;

public:
    Plotter(int w = 60, int h = 20);

    void addPoint(double x, double y);
    void clear();
    void setTitle(const std::string& t);
    void setXLabel(const std::string& label);
    void setYLabel(const std::string& label);

    // print plot to console
    void display();

    // and calculate and shows linear regression
    void showRegression();
};

#endif