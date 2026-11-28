#pragma once
#include <charconv>
#include <iostream>
#include <stdexcept>
#include <string>

struct EndOfInput {};

template<class T>
bool parseNumber(const std::string& token, T& value)
{
    auto end = token.data() + token.size();
    auto parsed = std::from_chars(token.data(), end, value);
    return parsed.ec == std::errc{} && parsed.ptr == end;
}

template<class Accept>
int readAmount(const std::string& prompt, Accept accept)
{
    for (std::string token;;)
    {
        std::cout << prompt;
        if (!(std::cin >> token)) throw EndOfInput{};
        int value;
        if (parseNumber(token, value) && accept(value)) return value;
        std::cout << "Invalid amount. Try again.\n";
    }
}
