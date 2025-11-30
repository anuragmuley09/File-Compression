#include "../header/node.hpp"

std::unordered_map<unsigned char, long long> buildFrequencyMap(const std::string& filename) {
    std::ifstream inputFile(filename, std::ios::binary);
    if (!inputFile.is_open()) {
        std::cerr << "Error: Cannot open file: " << filename << std::endl;
        std::cerr << "Ensure the 'inputs' folder exists and the file is inside it." << std::endl;
        return {};
    }

    std::unordered_map<unsigned char, long long> freqMap;
    unsigned char byte;
    while (inputFile.read(reinterpret_cast<char*>(&byte), 1)) {
        freqMap[byte]++;
    }
    return freqMap;
}



// Traverse the tree and generate Huffman codes.
void generateCodes(Node* root, const std::string& str, std::unordered_map<unsigned char, std::string>& huffmanCode) {
    if (!root) {
        return;
    }

    if (!root->left && !root->right) {
        huffmanCode[root->data] = str;
    }

    generateCodes(root->left, str + "0", huffmanCode);
    generateCodes(root->right, str + "1", huffmanCode);
}

// Delete the tree and free memory.
void cleanupTree(Node* root) {
    if (!root) {
        return;
    }
    cleanupTree(root->left);
    cleanupTree(root->right);
    delete root;
}


void printStats(const std::unordered_map<unsigned char, std::string>& huffmanCode, const std::unordered_map<unsigned char, long long>& freqMap, const Node* root){
    std::cout << "\n-----------------------------------\n";
    std::cout << "(char) <frequency> x <bit length>";
    std::cout << "\n-----------------------------------\n";
    long long totalBits = 0;
    for(const auto& it : huffmanCode) {
        totalBits += freqMap.at(it.first) * it.second.length();
        if (isprint(it.first)) {
            std::cout << "'" << it.first << "'";
        } else {
            std::cout << "(" << static_cast<int>(it.first) << ")";
        }
        std::cout << "\t" << freqMap.at(it.first) << " x " << it.second.length() << std::endl;
    }
    std::cout << "------------------" << std::endl;
    std::cout << "Total bits in compressed data: " << totalBits << " (" << totalBits / 8.0 << " bytes)" << std::endl;
    std::cout << "Original size: " << root->freq << " bytes" << std::endl;
    if (root->freq > 0) {
        double compressionRatio = (static_cast<double>(totalBits) / 8.0) / root->freq;
        std::cout << "Compression Ratio: " << std::fixed << std::setprecision(2) << compressionRatio * 100.0 << "% of original size" << std::endl;
    }
}

void printProgressBar(double progress) {
    const int barWidth = 70;
    std::cout << "[";
    int pos = barWidth * progress;
    for (int i = 0; i < barWidth; ++i) {
        if (i < pos) std::cout << "=";
        else if (i == pos) std::cout << ">";
        else std::cout << " ";
    }
    std::cout << "] " << std::fixed << std::setprecision(2) << progress * 100.0 << " %\r";
    std::cout.flush();
}