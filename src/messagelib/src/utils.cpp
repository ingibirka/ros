#include <iostream>
#include <cstring>
#include "messagelib/utils.h"

uint16_t checksum(uint8_t* data, size_t length){
    uint16_t su = 0;
    for (size_t i = 0; i < length; i++){
        su += data[i];
    }
    return su;
}

std::vector<uint8_t> float_to_bytes(float value){
    std::vector<uint8_t> bytes(sizeof(float));
    std::memcpy(bytes.data(), &value, sizeof(float));
    return bytes;
}