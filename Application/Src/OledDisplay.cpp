#include "OledDisplay.hpp"

namespace
{

	const uint8_t LETTERS[26][5] = {
        {0x7E, 0x11, 0x11, 0x11, 0x7E}, // A
        {0x7F, 0x49, 0x49, 0x49, 0x36}, // B
        {0x3E, 0x41, 0x41, 0x41, 0x22}, // C
        {0x7F, 0x41, 0x41, 0x22, 0x1C}, // D
        {0x7F, 0x49, 0x49, 0x49, 0x41}, // E
        {0x7F, 0x09, 0x09, 0x09, 0x01}, // F
        {0x3E, 0x41, 0x49, 0x49, 0x7A}, // G
        {0x7F, 0x08, 0x08, 0x08, 0x7F}, // H
        {0x00, 0x41, 0x7F, 0x41, 0x00}, // I
        {0x20, 0x40, 0x41, 0x3F, 0x01}, // J
        {0x7F, 0x08, 0x14, 0x22, 0x41}, // K
        {0x7F, 0x40, 0x40, 0x40, 0x40}, // L
        {0x7F, 0x02, 0x0C, 0x02, 0x7F}, // M
        {0x7F, 0x04, 0x08, 0x10, 0x7F}, // N
        {0x3E, 0x41, 0x41, 0x41, 0x3E}, // O
        {0x7F, 0x09, 0x09, 0x09, 0x06}, // P
        {0x3E, 0x41, 0x51, 0x21, 0x5E}, // Q
        {0x7F, 0x09, 0x19, 0x29, 0x46}, // R
        {0x46, 0x49, 0x49, 0x49, 0x31}, // S
        {0x01, 0x01, 0x7F, 0x01, 0x01}, // T
        {0x3F, 0x40, 0x40, 0x40, 0x3F}, // U
        {0x1F, 0x20, 0x40, 0x20, 0x1F}, // V
        {0x7F, 0x20, 0x18, 0x20, 0x7F}, // W
        {0x63, 0x14, 0x08, 0x14, 0x63}, // X
        {0x03, 0x04, 0x78, 0x04, 0x03}, // Y
        {0x61, 0x51, 0x49, 0x45, 0x43}  // Z
    };


	const uint8_t EMPTY[5] = {0, 0, 0, 0, 0};

	const uint8_t* getLetter(char character){

		//lower to upper letter
		if(character >= 'a' && character <= 'z'){
			character -= ('a'-'A');
		}

		if(character >= 'A' && character <= 'Z'){
			return LETTERS[character - 'A'];
		}

		return EMPTY;
	}

}

OledDisplay::OledDisplay(I2C_HandleTypeDef* i2c, uint8_t address): i2c_(i2c), address_(static_cast<uint16_t>(address << 1)){

}

bool OledDisplay::sendCommand(uint8_t command)
{
	uint8_t message[2] = {0x00, command};

	return HAL_I2C_Master_Transmit(i2c_,address_,message,sizeof(message), 100) == HAL_OK;

}

bool OledDisplay::init()
{
	ready_=false;

	if(HAL_I2C_IsDeviceReady(i2c_,address_,2,100) != HAL_OK){
		return false;
	}

	const uint8_t commands[]={
			0xAE,       // Display OFF
			0xD5, 0x80, // Clock configuration
			0xA8, 0x3F, // Multiplex 64 reda
			0xD3, 0x00, // Display offset
			0x40,       // Start line
			0x8D, 0x14, // Charge pump ON
			0x20, 0x00, // Horizontal addressing
			0xA1,       // Segment remap
			0xC8,       // COM scan direction
			0xDA, 0x12, // COM pin configuration
			0x81, 0x7F, // Contrast
			0xD9, 0xF1, // Precharge
			0xDB, 0x40, // VCOMH level
			0xA4,       // Display RAM content
			0xA6,       // Normal display
			0x2E,       // Disable scrolling
			0xAF        // Display ON
	};

	for(uint8_t command: commands){
		if(!sendCommand(command)){
			return false;
		}
	}

	ready_ = true;

	clear();

	return update();
}


void OledDisplay::clear(){
	for(uint16_t  i=0; i < BUFFER_MEMORY_SIZE; i++){
		buffer_[i]=0;
	}
}


bool OledDisplay::update(){
	if(!ready_){
		return false;
	}

	const uint8_t addressing[] =
	{
		0x21, 0x00, 0x7F,
		0x22,0x00,0x07
	};

	for(uint8_t command:addressing){
		if(!sendCommand(command)){
			return false;
		}
	}

	constexpr uint16_t CHUNK_SIZE = 32; //DATA CHUNKS - 1024/CHUNK = 32 transmition
	uint8_t message[CHUNK_SIZE + 1];
	message[0] = 0x40; //for data transmition

	for(uint16_t offset = 0; offset < BUFFER_MEMORY_SIZE; offset += CHUNK_SIZE){
		for (uint16_t i = 0; i < CHUNK_SIZE; ++i)
		{
		   message[i + 1] = buffer_[offset + i];
		 }

		if(HAL_I2C_Master_Transmit(i2c_, address_, message, sizeof(message), 100) != HAL_OK){
				return false;
		}
	}

	return true;
}

void OledDisplay::drawPixel(uint16_t x, uint16_t y)
{

    if (x >= WIDTH || y >= HEIGHT)
    {
        return;
    }

    // 1 bajt predstavlja 8 vertikalnih piksela
    uint16_t index = x + (y / 8) * WIDTH;

    uint8_t bitmask = 1u << (y%8);
    buffer_[index] |= bitmask;

}

void OledDisplay::drawChar(uint16_t x, uint16_t y, char character, uint8_t scale){

	const uint8_t* letter = getLetter(character);

	for(uint8_t column = 0 ; column < FONT_WIDTH; column++)
	{
		for(uint8_t row = 0; row < FONT_HEIGHT; row++)
		{
			//pixel off
			if((letter[column] & (1u<<row)) == 0)
			{
				continue;
			}

			//if pixel is on - draw and scale if needed
			for(uint8_t dx=0; dx < scale; dx++)
			{
				for(uint8_t dy=0; dy < scale; dy++)
				{
					drawPixel(x+column*scale+dx, y+row*scale+dy);
				}
			}

		}
	}
}


void OledDisplay::drawText(uint16_t x, uint16_t y, const char* text, uint8_t scale)
{
	while(*text != '\0')
	{
		// FONT 5x7; if there is no space for letter
		if(x + 5u*scale > WIDTH)
		{
			break;
		}

		drawChar(x,y, *text, scale);

		x += 6u*scale; //move position right  by letter width + space between

		text++;

	}
}

bool OledDisplay::showState(AlarmState state)
{
	if(!ready_) return false;

	clear();

	drawText(43,4,"AleRTOS");
	drawText(49,20,"STATE");

	switch(state){
		case AlarmState::Inactive:
			drawText(16,36,"INACTIVE",2);
			break;

		case AlarmState::Active:
			drawText(34,36,"ACTIVE",2);
			break;

		case AlarmState::Alert:
			drawText(34,36,"ALERT",2);
			break;
	}

	return update();

}
