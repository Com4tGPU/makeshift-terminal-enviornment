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
        std::cout << user << "@" << computer << " "
            << std::filesystem::current_path().string()
            << " $ " << std::flush;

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
