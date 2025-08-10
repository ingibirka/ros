#pragma once

#include "AbstractMessage.h"

struct ImuMsg : public AbstractMessage {
	static const uint8_t type;
	static const uint8_t length = 12;
	
	float roll = 0;
	float pitch = 0;
	float yaw = 0;
	
	void pack(std::vector<uint8_t>& container) override;
	bool parse(std::vector<uint8_t>& container) override;
};
