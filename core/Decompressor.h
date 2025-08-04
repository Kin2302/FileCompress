#pragma once
#include<string>
#include<../models/HuffmanNode.h>

class Decompressor
{
private:
    /* data */
    std::string inputFile;
    std::string outputFile;

    HuffmanNode* deserializeTree(const std::string& data, int& index);
public:
    Decompressor(const std::string& inputFile , const std::string& outputFile);
    void decompress();
};


