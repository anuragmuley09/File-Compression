#ifndef Node_hpp
#define Node_hpp

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <queue>
#include <memory>
#include <iomanip>


struct Node {
    unsigned char data;
    long long freq; // Use long long for frequency to handle large files
    Node *left, *right;

    Node(unsigned char data, long long freq) : data(data), freq(freq), left(nullptr), right(nullptr) {}
};

struct CompareNodes {
    bool operator()(Node* const n1, Node* const n2) const {
        return n1->freq > n2->freq;
    }
};

std::unordered_map<unsigned char, long long> buildFrequencyMap(const std::string& filename);
void generateCodes(Node* root, const std::string& str, std::unordered_map<unsigned char, std::string>& huffmanCode);
void cleanupTree(Node* root);

void printStats(const std::unordered_map<unsigned char, std::string>& huffmanCode, const std::unordered_map<unsigned char, long long>& freqMap, const Node* root);

void printProgressBar(double progress);

#endif