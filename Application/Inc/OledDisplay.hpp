/*
 * OledDisplay.hpp
 *
 *  Created on: Nov 19, 2026
 *      Author: Dora_
 */

#pragma once

#include "AlarmState.hpp"

#include "stm32f4xx_hal.h"

class OledDisplay
{
public:
	explicit OledDisplay(I2C_HandleTypeDef* i2c, uint8_t address = 0x3C);

	bool init();

	bool showState(AlarmState state);




private:
	static constexpr uint16_t  WIDTH = 128;
	static constexpr uint16_t  HEIGHT = 64;


	static constexpr uint16_t BUFFER_MEMORY_SIZE = (WIDTH * HEIGHT)/8;

	I2C_HandleTypeDef* i2c_;
	uint16_t address_;
	uint8_t buffer_[BUFFER_MEMORY_SIZE]{};

	bool ready_ = false;
	bool sendCommand(uint8_t command);

	void clear();

	static constexpr uint8_t FONT_WIDTH = 5;
	static constexpr uint8_t FONT_HEIGHT = 7;

	void drawPixel(uint16_t x, uint16_t y);
	void drawChar(uint16_t x, uint16_t y, char character, uint8_t scale);
	void drawText(uint16_t x, uint16_t y, const char* text, uint8_t scale=1);
	bool update();


};
