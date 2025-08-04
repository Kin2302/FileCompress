#include"Decompressor.h"
#include<iostream>
#include <fstream>
#include <bitset>
Decompressor::Decompressor(const std::string& inputFile , const std::string& outputFile): inputFile(inputFile), outputFile(outputFile) {}

HuffmanNode* Decompressor::deserializeTree(const std::string& data, int& index){
    if(index >= data.size()) return nullptr;

    if(data[index] == '1'){
        index++;
        char ch = data[index++];
        return new HuffmanNode(ch , 0);
    }else {
        index++;
        HuffmanNode* left = deserializeTree(data , index);
        HuffmanNode* right = deserializeTree(data , index);
        return new HuffmanNode( '\0' , 0 , left , right);
    }
    return nullptr;
}

void Decompressor::decompress(){
    std::ifstream in(inputFile , std::ios::binary);
    std::ofstream out(outputFile , std::ios::binary);
    if (!in || !out) {
        std::cerr << "Không thể mở file.\n";
        return;
    }


    int treeSize = 0;
    treeSize |=   (static_cast<unsigned char> (in.get()) << 8 );
    treeSize |= (static_cast<unsigned char> (in.get())  );

    std::string treeStr(treeSize, '\0');
    in.read(&treeStr[0] , treeSize);

    unsigned char padding = in.get();
    
    std::string bitString;
    char byte;
    while (in.get(byte)){
        std::bitset<8> bits(static_cast<unsigned char> (byte));
        bitString += bits.to_string();
    }
    if(padding > 0 ){
        bitString.erase(bitString.end() - padding , bitString.end());
    }

    int index = 0;
    HuffmanNode* root = deserializeTree(treeStr, index);

    HuffmanNode* current = root;

    for (char bit : bitString){
        if (bit == '0' ) current = current->left;
        else if (bit == '1' ) current = current->right;

        if (!current->left && !current->right) {
            out.put(current->ch);
            current = root;
        }
    }
    in.close();
    out.close();
    std::cout <<"Da giai nen o: " <<outputFile;
}
    