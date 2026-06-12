#include "App.h"

#include <exception>
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    std::string databasePath = "college.db";
    if (argc > 1) {
        databasePath = argv[1];
    }

    try {
        App app(databasePath);
        app.run();
        std::cout << "\nGoodbye.\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "Fatal error: " << error.what() << "\n";
        return 1;
    }
}
