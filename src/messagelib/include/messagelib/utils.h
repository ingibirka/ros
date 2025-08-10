#pragma once

#include <cstdint>
#include <cstddef>
#include <vector>

uint16_t checksum(uint8_t* data, size_t length);
std::vector<uint8_t> float_to_bytes(float value);