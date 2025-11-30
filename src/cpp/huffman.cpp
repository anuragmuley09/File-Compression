#include "../header/huffman.hpp"


void show_codes(const std::unordered_map<unsigned char, std::string>& huffmanCode) {
    for(auto it : huffmanCode) {
        std::cout << it.first << " - " << it.second << std::endl;
    }
}


int compress_file(const std::string& baseFilename) {
    std::cout << "Ensure 'inputs', 'outputs', and 'encoded' folders exist." << std::endl;
    std::cout << "Place a file in the 'inputs' folder." << std::endl;
    std::cout << "Enter the filename to compress (e.g., sample.bmp): ";
    // std::cin >> baseFilename;

    // --- Construct full file paths ---
    std::string inputPath = "uploads/" + baseFilename;
    std::string encodedPath = "encoded/" + baseFilename + ".huf";
    std::string decodedPath = "outputs/decoded-" + baseFilename;

    std::cout << "\nProcessing: " << inputPath << std::endl;
    
    std::unordered_map<unsigned char, long long> freqMap = buildFrequencyMap(inputPath);

    if (freqMap.empty()) {
        return 1; // error; handled in main.cc
    }

    std::priority_queue<Node*, std::vector<Node*>, CompareNodes> minHeap;

    for (auto const it : freqMap) {
        // minHeap.push(new Node(data, freq));
        minHeap.push(new Node(it.first, it.second));
    }

    Node* root = nullptr;

    if (minHeap.size() == 1) {
        Node* child = minHeap.top();
        minHeap.pop();
        root = new Node('$', child->freq);
        root->left = child;
    } else {
        while (minHeap.size() > 1) {
            Node* left = minHeap.top();
            minHeap.pop();

            Node* right = minHeap.top();
            minHeap.pop();

            Node* internalNode = new Node('$', left->freq + right->freq);
            internalNode->left = left;
            internalNode->right = right;

            minHeap.push(internalNode);
        }
    }

    root = minHeap.top();

    std::unordered_map<unsigned char, std::string> huffmanCode;
    generateCodes(root, "", huffmanCode);

    std::cout << "\n--- Huffman Codes Generated ---" << std::endl;

    show_codes(huffmanCode);

    std::cout << "\nEncoding file..." << std::endl;
    writeEncoded(root, huffmanCode, inputPath, encodedPath);

    std::cout << "Decoding file..." << std::endl;
    decodeFile(root, encodedPath, decodedPath);

    printStats(huffmanCode, freqMap, root);

    cleanupTree(root);


    return 0; // success
}