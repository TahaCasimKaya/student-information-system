
#ifndef VALIDATION_HPP
#define VALIDATION_HPP

#include <string>
#include <cctype>

// Check whether a string contains only whitespace.
inline bool isEmpty(const std::string& value) {
    for (char character : value) {
        if (!std::isspace(static_cast<unsigned char>(character))) {
            return false;
        }
    }
    return true;
}

// Simple email format validation.
inline bool isValidEmail(const std::string& email) {
    size_t atPosition = email.find('@');
    size_t dotPosition = email.rfind('.');

    if (atPosition == std::string::npos ||
        dotPosition == std::string::npos) {
        return false;
    }

    if (atPosition == 0 || dotPosition <= atPosition + 1) {
        return false;
    }

    if (dotPosition == email.length() - 1) {
        return false;
    }

    if (email.find(' ') != std::string::npos) {
        return false;
    }

    return true;
}

#endif
