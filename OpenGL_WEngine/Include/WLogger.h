#ifndef W_LOGGER_H
#define W_LOGGER_H

#include <string>
#include <iostream>

namespace WLogger {
    void Log(const std::string& inputStr);
    void Log(const char* inputStr);

    void Warn(const std::string& inputStr);
    void Warn(const char* inputStr);

    void Err(const std::string& inputStr);
    void Err(const char* inputStr);
}

#endif
