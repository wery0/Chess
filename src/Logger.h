#pragma ONCE
#include <chrono>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>

std::string get_date_time();

namespace Logger {

//    static std::ofstream out(R"(C:\Users\wery0\ClionProjects\Chess\logs\)" + get_date_time() + ".txt");
    static std::ofstream out(R"(C:\Users\wery0\ClionProjects\Chess\logs\commonlog.txt)");
#define INFO(message) \
out << "[" << __FILE__ << ":" << __LINE__ << "]: " << message << std::endl;

};