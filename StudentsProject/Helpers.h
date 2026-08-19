#pragma once

#include <string>

int getIntInput(std::string question, std::pair<int, int> range);
double getDoubleInput(std::string question, std::pair<double, double> range = std::pair<double,double>{static_cast<double>(0), static_cast<double>(100)});
std::string getStringInput(std::string question, std::pair<int, int> length = {3, 100}, bool acceptSpaces = true, bool acceptEmpty = false);