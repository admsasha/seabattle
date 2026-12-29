#pragma once
#include <string>
#include <variant>
#include <map>

using ScreenParams = std::map<std::string, std::variant<int, double, std::string>>;
