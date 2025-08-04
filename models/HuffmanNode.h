#pragma once

struct HuffmanNode
{

    char ch;
    int freq;
    HuffmanNode* left;
    HuffmanNode* right;

    HuffmanNode(char ch , int freq , HuffmanNode* left = nullptr , HuffmanNode* right = nullptr): ch(ch), freq(freq), left(left), right(right){}
};

struct Compare{
    bool operator()(HuffmanNode* a , HuffmanNode* b){
        return a->freq > b->freq;
    }
};
