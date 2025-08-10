#pragma once
#include <vector>
#include <cstdint>
struct AbstractMessage {
	AbstractMessage() = default;
	virtual ~AbstractMessage() = default;
	
	static const uint8_t type = 0xFF; // Уникальный ID сообщения
	static const uint8_t length = 0; // Длина полезной нагрузки (если известна)
	
	/// Сериализация: собирает полную посылку для отправки по UDP
	virtual void pack(std::vector<uint8_t>& container) = 0;
	
	/// Десериализация: разбирает полезную нагрузку
	virtual bool parse(std::vector<uint8_t>& container) = 0;
};
