#include "../header/helpers.hpp"
#include <fstream>
#include <sstream>

std::string parseHtmlFile(const std::string& file_path) {
    std::ifstream file(file_path);
    if(!file.is_open()) return "<h1>File Not Found</h1>";

    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}
