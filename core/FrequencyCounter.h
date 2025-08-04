#pragma once
#include<unordered_map>
#include<string>

class FrequencyCounter{
    public:
        std::unordered_map<char , int> buildMap(const std::string& fileName);
};