#include"FrequencyCounter.h"
#include<fstream>
#include<iostream>

    std::unordered_map<char , int>FrequencyCounter::buildMap(const std::string& fileName){
        std::unordered_map<char , int > freqMap;
        std::ifstream inFile(fileName , std::ios::binary);

        if(!inFile){
            std::cerr <<"File de doc ko mo duoc";
            return freqMap;
        }
        char ch;
        while(inFile.get(ch)){
            freqMap[ch]++;
        }
        inFile.close();
        return freqMap;

    }
