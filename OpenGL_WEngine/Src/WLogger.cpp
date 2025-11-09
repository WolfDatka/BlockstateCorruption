#include "WLogger.h"

void WLogger::Log(const std::string& inputStr) {
    std::cout << "[LOG] " << inputStr << '\n';
}

void WLogger::Log(const char* inputStr) {
    std::cout << "[LOG] " << inputStr << '\n';
}


void WLogger::Warn(const std::string& inputStr) {
    std::cout << "[WARN] " << inputStr << '\n';
}

void WLogger::Warn(const char* inputStr) {
    std::cout << "[WARN] " << inputStr << '\n';
}


void WLogger::Err(const std::string& inputStr) {
    std::cerr << "[ERR] " << inputStr << '\n';
}

void WLogger::Err(const char* inputStr) {
    std::cerr << "[ERR] " << inputStr << '\n';
}
