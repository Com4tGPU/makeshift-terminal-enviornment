#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <string>

std::string getEnv(const char* name, const char* fallback) {
    const char* value = std::getenv(name);
    return value ? value : fallback;
}

int main() {
#ifdef _WIN32
    const std::string user = getEnv("USERNAME", "user");
    const std::string computer = getEnv("COMPUTERNAME", "computer");
#else
    const std::string user = getEnv("USER", "user");
    const std::string computer = getEnv("HOSTNAME", "computer");
#endif

    std::string command;

    while (true) {
        std::cout 
            << "\033[1m\033[38;2;255;255;0m" // Bold Yellow
            << user // Username
            << "\033[38;2;255;255;255m@\033[38;2;0;255;0m" // White @ Green
            << computer // Hostname
            << "\033[38;2;255;255;255m:\033[38;2;0;255;255m" // White : Cyan
            << std::filesystem::current_path().string() // Current path
            << "\033[38;2;255;255;255m$\033[0m " // White $, Then reset formatting
            << std::flush;

        if (!std::getline(std::cin, command) ||
            command == "exit" || command == "quit") {
            break;
        }

        if (!command.empty()) {
            std::system(command.c_str());
        }
    }

    return 0;
}
