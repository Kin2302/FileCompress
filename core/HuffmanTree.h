#pragma once

#include<unordered_map>
#include<map>
#include<string>
#include<../models/HuffmanNode.h>
class HuffmanTree
{
private:
    HuffmanNode* root;
    std::map<char , std::string> codeTable;

    void buildTree(const std::unordered_map<char , int >& freqMap);
    void generateCodes(HuffmanNode* node , const std::string& code);
    void freeTree(HuffmanNode* node);
    
public:
    HuffmanTree(const std::unordered_map<char , int>& freqMap);
    ~HuffmanTree();

    void generateCodes();
    const std::map<char , std::string>& getCodeTable() const;
    HuffmanNode* getRoot () const;
};


