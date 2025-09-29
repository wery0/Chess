#include "Logger.h"

std::string get_date_time() {
    auto t = std::time(nullptr);
    auto tm = *std::localtime(&t);
    std::stringstream ss;
    ss << std::put_time(&tm, "%Y-%m-%dT%Hh%Mm%Ss");
    return ss.str();
}
