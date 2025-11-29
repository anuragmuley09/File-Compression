#ifndef Decode_hpp
#define Decode_hpp

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <queue>
#include <memory>
#include <iomanip>
#include "node.hpp"

void decodeFile(Node* root, const std::string& encodedFileName, const std::string& decodedFileName);

#endif