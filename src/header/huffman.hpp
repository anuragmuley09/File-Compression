#ifndef Huffman_hpp
#define Huffman_hpp

#include <iostream>
#include "node.hpp"
#include "encode.hpp"
#include "decode.hpp"
#include <unordered_map>

int compress_file(const std::string& baseFileName);
void show_codes(const std::unordered_map<unsigned char, std::string>& huffmanCode);

#endif