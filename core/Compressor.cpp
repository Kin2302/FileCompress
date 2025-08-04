#include<iostream>
#include"Compressor.h"
#include"HuffmanTree.h"
#include"FrequencyCounter.h"
#include <fstream>
#include <bitset>
#include <sys/stat.h>
Compressor::Compressor(const std::string& inputFile, const std::string& outputFile) : inputFile(inputFile), outputFile(outputFile){}


void Compressor::serializeTree(HuffmanNode* node, std::string& out){
    if(!node) return;

    if(!node->left && !node->right ){
        out+= "1";
        out+= node->ch;
    }else {
        out +="0";
        serializeTree(node->left , out);
        serializeTree(node->right , out);
    }
}

std::streamoff getFileSize(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary | std::ios::ate);
    return file.tellg();
}

void Compressor::compress(){
    FrequencyCounter fc ;
    auto freqMap = fc.buildMap(inputFile);

    HuffmanTree tree(freqMap);
    auto tableCode = tree.getCodeTable();

    // for (const auto& pair : tableCode) {
    // if (pair.first == '\n') std::cout << "'\\n' : ";
    // else if (pair.first == '\r') std::cout << "'\\r' : ";
    // else std::cout << "'" << pair.first << "' : ";

    // std::cout << pair.second << "\n";
    // }
    
    std::string serializeCode;
    serializeTree(tree.getRoot() , serializeCode);
    std::cout << "Serialize Huffman Tree: " << serializeCode << "\n";

    std::ifstream in(inputFile , std::ios::binary);
    std::ofstream out(outputFile , std::ios::binary);

    if (!in || !out){
        std::cerr <<"File loi"<<std::endl;
        return;
    }

    uint16_t treeSize = serializeCode.size();
    out.put((treeSize>>8) & 0xFF);
    out.put(treeSize & 0xFF);

    for (char ch : serializeCode){
        out.put(ch);
    }

    const size_t BUFFER_SIZE = 4096;
    std::string bitString;
    char buffer[BUFFER_SIZE];
    std::streamoff totalSize = getFileSize(inputFile);
    std::streamoff processed = 0;
    int lastPercent = -1;
    while (in.read(buffer, BUFFER_SIZE) || in.gcount() > 0) {
        std::streamsize bytesRead = in.gcount();
        processed += bytesRead;
        int percent = (totalSize > 0) ? static_cast<int>(processed * 100 / totalSize) : 100;
        if (percent != lastPercent && percent % 5 == 0) {
            std::cout << "\rCompressing: " << percent << "%" << std::flush;
            lastPercent = percent;
        }
        for (std::streamsize i = 0; i < bytesRead; ++i) {
            bitString += tableCode[buffer[i]];
            while (bitString.size() >= 8) {
                std::bitset<8> bits(bitString.substr(0, 8));
                out.put(static_cast<char>(bits.to_ullong()));
                bitString.erase(0, 8);
            }
        }
    }
    std::cout << "\rCompressing: 100%\n";
    // Tính padding cho phần còn lại
    int padding = (8 - (bitString.size() % 8)) % 8;
    out.put(static_cast<char>(padding));
    // Bổ sung padding vào bitString
    bitString.append(padding, '0');
    // Ghi nốt phần còn lại
    for (size_t i = 0; i < bitString.size(); i += 8) {
        std::bitset<8> bits(bitString.substr(i, 8));
        out.put(static_cast<char>(bits.to_ullong()));
    }
    in.close();
    out.close();
    std::cout << "File da duoc nen vao " << outputFile;


    std::streamoff originalSize = getFileSize(inputFile);
    std::streamoff compressedSize = getFileSize(outputFile);

    if (originalSize > 0) {
        double ratio = (double)compressedSize / originalSize * 100.0;
        std::cout << "Original size    : " << originalSize << " bytes\n";
        std::cout << "Compressed size  : " << compressedSize << " bytes\n";
        std::cout << "Compression ratio: " << ratio << " %\n";
    } else {
        std::cout << "Original file is empty.\n";
    }

    

}