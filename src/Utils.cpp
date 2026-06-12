#include "Utils.h"

#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>

namespace Utils {

std::string trim(const std::string& value) {
    std::string::size_type start = value.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) {
        return "";
    }
    std::string::size_type end = value.find_last_not_of(" \t\r\n");
    return value.substr(start, end - start + 1);
}

std::string readFile(const std::string& path) {
    std::ifstream file(path.c_str());
    if (!file) {
        throw std::runtime_error("Could not open file: " + path);
    }

    std::ostringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

std::string promptLine(const std::string& label, bool allowEmpty) {
    while (true) {
        std::cout << label;
        std::string value;
        std::getline(std::cin, value);
        value = trim(value);

        if (allowEmpty || !value.empty()) {
            return value;
        }

        std::cout << "Value cannot be empty. Try again.\n";
    }
}

int promptInt(const std::string& label, int minValue, int maxValue) {
    while (true) {
        std::string value = promptLine(label, false);
        std::stringstream stream(value);
        int number = 0;
        char extra = '\0';

        if ((stream >> number) && !(stream >> extra) && number >= minValue && number <= maxValue) {
            return number;
        }

        std::cout << "Enter a number from " << minValue << " to " << maxValue << ".\n";
    }
}

double promptDouble(const std::string& label, double minValue, double maxValue) {
    while (true) {
        std::string value = promptLine(label, false);
        std::stringstream stream(value);
        double number = 0.0;
        char extra = '\0';

        if ((stream >> number) && !(stream >> extra) && number >= minValue && number <= maxValue) {
            return number;
        }

        std::cout << "Enter a number from " << minValue << " to " << maxValue << ".\n";
    }
}

bool confirm(const std::string& label) {
    while (true) {
        std::string answer = promptLine(label + " (y/n): ", false);
        if (answer == "y" || answer == "Y" || answer == "yes" || answer == "YES") {
            return true;
        }
        if (answer == "n" || answer == "N" || answer == "no" || answer == "NO") {
            return false;
        }
        std::cout << "Please enter y or n.\n";
    }
}

void pause() {
    std::cout << "\nPress Enter to continue...";
    std::string ignored;
    std::getline(std::cin, ignored);
}

void printHeader(const std::string& title) {
    std::cout << "\n============================================================\n";
    std::cout << title << "\n";
    std::cout << "============================================================\n";
}

std::string gradeFromMarks(double marks) {
    if (marks >= 90.0) {
        return "A+";
    }
    if (marks >= 80.0) {
        return "A";
    }
    if (marks >= 70.0) {
        return "B";
    }
    if (marks >= 60.0) {
        return "C";
    }
    if (marks >= 50.0) {
        return "D";
    }
    if (marks >= 40.0) {
        return "E";
    }
    return "F";
}

}
