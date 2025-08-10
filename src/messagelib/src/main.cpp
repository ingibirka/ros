#include <iostream>
#include <vector>
#include "messagelib/ImuMsg.h"
#include "messagelib/utils.h"

int main() {
    ImuMsg original;
    original.roll = 1.28f;
    original.pitch = 4.7f;
    original.yaw = -7.9f;

    std::cout << "Original data:" << std::endl;
    std::cout << "Roll: " << original.roll << std::endl;
    std::cout << "Pitch: " << original.pitch << std::endl;
    std::cout << "Yaw: " << original.yaw << std::endl;

    std::vector<uint8_t> packed_data;
    original.pack(packed_data);

    ImuMsg received;

    bool success = received.parse(packed_data);

    if (success) {
        std::cout << "\nParse successful! Received data:" << std::endl;
        std::cout << "Roll: " << received.roll << std::endl;
        std::cout << "Pitch: " << received.pitch << std::endl;
        std::cout << "Yaw: " << received.yaw << std::endl;
    } else {
        std::cout << "\nParse failed!" << std::endl;
    }

    return 0;
}