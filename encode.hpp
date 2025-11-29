#ifndef Encode_hpp
#define Encode_hpp

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <queue>
#include <memory>
#include <iomanip>
#include "node.hpp"

void writeEncoded(Node* root, std::unordered_map<unsigned char, std::string>& huffmanCode, const std::string& inputFile, const std::string& encodedFile);


#endif