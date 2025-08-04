#pragma once

#include<string>
#include<../models/HuffmanNode.h>
class Compressor
{
private:
    std::string inputFile;
    std::string outputFile;
    void serializeTree(HuffmanNode* node, std::string& out);

public:
    Compressor(const std::string& inputFile ,const std::string& outputFile);
    void compress();
    

};


