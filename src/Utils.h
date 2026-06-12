#ifndef UTILS_H
#define UTILS_H

#include <string>

namespace Utils {
    std::string trim(const std::string& value);
    std::string readFile(const std::string& path);

    std::string promptLine(const std::string& label, bool allowEmpty);
    int promptInt(const std::string& label, int minValue, int maxValue);
    double promptDouble(const std::string& label, double minValue, double maxValue);
    bool confirm(const std::string& label);

    void pause();
    void printHeader(const std::string& title);

    std::string gradeFromMarks(double marks);
}

#endif
