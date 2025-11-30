#include "../header/encode.hpp"
#include <filesystem>
#include <system_error>


// Writes the encoded data to a file, including metadata.
void writeEncoded(Node* root, std::unordered_map<unsigned char, std::string>& huffmanCode, const std::string& inputFile, const std::string& encodedFile) {
    
    {
        std::filesystem::path outPath(encodedFile);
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
    
    
    std::ofstream writeFile(encodedFile, std::ios::binary);
    std::ifstream readFile(inputFile, std::ios::binary);

    if(!writeFile.is_open() || !readFile.is_open()){
        std::cerr << "Error: Could not open files for read/write." << std::endl;
        std::cerr << "Input: " << inputFile << ", Output: " << encodedFile << std::endl;
        std::cerr << "Ensure the 'encoded' folder exists." << std::endl;
        return;
    }   

    // WRITE METADATA
    // 1. Write the total number of characters (original file size) to the file header.
    // This tells the decoder when to stop.
    long long originalSize = root->freq;
    writeFile.write(reinterpret_cast<const char*>(&originalSize), sizeof(originalSize));

    readFile.seekg(0, std::ios::end);
    long long totalFileSize = readFile.tellg();
    readFile.seekg(0, std::ios::beg);
    long long bytesProcessed = 0;

    unsigned char byte;
    std::string bitBuffer;
    while(readFile.read(reinterpret_cast<char*>(&byte), 1)){
        bitBuffer += huffmanCode.at(byte);

        while(bitBuffer.size() >= 8) {
            unsigned char b = 0;
            for(int i=0;i<8;i++){
                b = (b << 1) | (bitBuffer[i] - '0');
            }
            writeFile.put(b);
            bitBuffer.erase(0, 8);
        }

        bytesProcessed++;
        if (bytesProcessed % 4096 == 0 || bytesProcessed == totalFileSize) {
            printProgressBar(static_cast<double>(bytesProcessed) / totalFileSize);
        }
    }

    if(!bitBuffer.empty()){
        while(bitBuffer.size() < 8) bitBuffer += '0';
        unsigned char b = 0;
        for(int i=0;i<8;i++) b = (b << 1) | (bitBuffer[i] - '0');
        writeFile.put(b);
    }

    std::cout << std::endl;

    writeFile.close();
    readFile.close();
}
