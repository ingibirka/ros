#include "messagelib/ImuMsg.h"
#include "messagelib/utils.h"
#include <iostream>
#include <cstring>

const uint8_t START_BYTE = 0xAA;
const uint8_t ImuMsg::type = 0x01;

void ImuMsg::pack(std::vector<uint8_t>& container){
    container.clear();
    container.push_back(START_BYTE);
    container.push_back(ImuMsg::type);

    std::vector<uint8_t> roll_bytes = float_to_bytes(roll);
    std::vector<uint8_t> pitch_bytes = float_to_bytes(pitch);
    std::vector<uint8_t> yaw_bytes = float_to_bytes(yaw);

    container.insert(container.end(), roll_bytes.begin(), roll_bytes.end());
    container.insert(container.end(), pitch_bytes.begin(), pitch_bytes.end());
    container.insert(container.end(), yaw_bytes.begin(), yaw_bytes.end());

    uint16_t su = checksum(&container[1], ImuMsg::length + 1);
    container.push_back(static_cast<uint8_t>(su & 0xFF)); 
    container.push_back(static_cast<uint8_t>(su >> 8)); 

}


bool ImuMsg::parse(std::vector<uint8_t>& container){
    if (container.size() != (1 + 1 + ImuMsg::length + 2) || container[0] != START_BYTE || 
        container[1] != ImuMsg::type) {
        return false; 
    }
    uint16_t calculated_checksum = checksum(&container[1], ImuMsg::length + 1); // посчитаем контрoльную сумму
    uint8_t checksum_low = container[container.size() - 2];
    uint8_t checksum_high = container[container.size() - 1];
    uint16_t received_checksum = (static_cast<uint16_t>(checksum_high) << 8) | checksum_low;

    if (calculated_checksum != received_checksum) {
        return false;
    }

    std::memcpy(&roll, &container[2], sizeof(float));
    std::memcpy(&pitch, &container[6], sizeof(float));
    std::memcpy(&yaw, &container[10], sizeof(float));

    return true;

}