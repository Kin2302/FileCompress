#include"core/Compressor.h"
#include"core/Decompressor.h"
#include<iostream>
int main(){
    Compressor cp("D:\\FileCompressorOop\\data\\input.txt","D:\\FileCompressorOop\\data\\output.bin");
    cp.compress();
    Decompressor dp ("D:\\FileCompressorOop\\data\\output.bin" , "D:\\FileCompressorOop\\data\\output.txt");
    dp.decompress();
    
}


    