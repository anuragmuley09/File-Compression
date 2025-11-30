#include "../header/decode.hpp"
#include <filesystem>
#include <system_error>

void decodeFile(Node* root, const std::string& encodedFileName, const std::string& decodedFileName) {
    if (!root) return;

    {
        std::filesystem::path outPath(decodedFileName);
        auto outDir = outPath.parent_path();
        if(!outDir.empty() && !std::filesystem::exists(outDir)) {
            std::error_code ec;
            std::filesystem::create_directories(outDir, ec);
            if(ec) {
                std::cerr << "cannot create " << outDir << ": " << ec.message() << std::endl;
                return;
            }
        }
    }

    std::ifstream inputFile(encodedFileName, std::ios::binary);
    std::ofstream outputFile(decodedFileName, std::ios::binary);
    if (!inputFile.is_open() || !outputFile.is_open()) {
        std::cerr << "Error: Could not open files for read/write." << std::endl;
        std::cerr << "Input: " << encodedFileName << ", Output: " << decodedFileName << std::endl;
        std::cerr << "Ensure the 'outputs' and 'encoded' folders exist." << std::endl;
        return;
    }

    // READ METADATA
    long long originalSize = 0;
    inputFile.read(reinterpret_cast<char*>(&originalSize), sizeof(originalSize));
    if (originalSize == 0) {
        inputFile.close();
        outputFile.close();
        return;
    }

    inputFile.seekg(0, std::ios::end);
    long long totalFileSize = inputFile.tellg();
    inputFile.seekg(sizeof(originalSize), std::ios::beg);
    long long bytesProcessed = 0;

    Node* currentNode = root;
    unsigned char byte;
    long long decodedCharCount = 0;

    while (inputFile.read(reinterpret_cast<char*>(&byte), 1) && decodedCharCount < originalSize) {
        for (int i = 7; i >= 0; --i) {
            int bit = (byte >> i) & 1;
            currentNode = bit ? currentNode->right : currentNode->left;

            if (currentNode && !currentNode->left && !currentNode->right) {
                outputFile.put(currentNode->data);
                decodedCharCount++;
                currentNode = root;

                if (decodedCharCount == originalSize) {
                    break;
                }
            }
        }
        bytesProcessed++;
        if (bytesProcessed % 4096 == 0 || (bytesProcessed + sizeof(originalSize)) == totalFileSize) {
            printProgressBar(static_cast<double>(bytesProcessed) / (totalFileSize - sizeof(originalSize)));
        }
    }

    std::cout << std::endl;
    inputFile.close();
    outputFile.close();
}
