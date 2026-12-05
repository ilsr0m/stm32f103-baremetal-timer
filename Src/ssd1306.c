#include "ssd1306.h"

static uint8_t frame_buffer[SSD1306_PAGE_COUNT][SSD1306_WIDTH] = {0};

I2C_Status_t SSD1306_Init(void) {
	I2C_Status_t i2c_status = I2C_OK;
	
	i2c_status = I2C_Start();
	if(i2c_status != I2C_OK) 
		return i2c_status;
	
	i2c_status = I2C_SendAddress(SSD1306_ADDRESS);
	if(i2c_status != I2C_OK) 
		return i2c_status;
	
	uint8_t init_commands[] = 
	{ 
		SSD1306_CONTROL_CMD, 
		SSD1306_DISPLAY_OFF, 
		SSD1306_MULTIPLEX, 
		SSD1306_HEIGHT - 1U,
		SSD1306_COM_PINS,
		0x12,
		SSD1306_DISPLAY_OFFSET,
		0x00,
		SSD1306_START_LINE,
		SSD1306_CHARGE_PUMP,
		SSD1306_CHARGE_ON,
		SSD1306_ALL_ON_RESUME,
		SSD1306_MEMORY_ADDRESSING_MODE,
		SSD1306_PAGE_ADDRESSING_MODE,
		SSD1306_DISPLAY_ON
	};
	
	for (uint8_t i = 0; i < (sizeof(init_commands)/sizeof(uint8_t)); i++)
	{
		i2c_status = I2C_WriteByte(init_commands[i]);
		if(i2c_status != I2C_OK) 
			return i2c_status;
	}
	
	I2C_Stop();
	
	return i2c_status;
}

void SSD1306_Clear(void) {
	memset(frame_buffer, 0, sizeof(frame_buffer));
}

I2C_Status_t SSD1306_Update(void){
	I2C_Status_t i2c_status = I2C_OK;
	for(uint8_t page = 0; page < SSD1306_PAGE_COUNT; page++){
		
		i2c_status = I2C_Start();
		if(i2c_status != I2C_OK) 
			return i2c_status;
		
		i2c_status = I2C_SendAddress(SSD1306_ADDRESS);
		if(i2c_status != I2C_OK) 
			return i2c_status;
		
		i2c_status = I2C_WriteByte(SSD1306_CONTROL_CMD);
		if(i2c_status != I2C_OK) 
			return i2c_status;
		
		i2c_status = I2C_WriteByte(0xB0 | page);
		if(i2c_status != I2C_OK) 
			return i2c_status;
		i2c_status = I2C_WriteByte(0x00);
		if(i2c_status != I2C_OK) 
			return i2c_status;
		i2c_status = I2C_WriteByte(0x10);
		if(i2c_status != I2C_OK) 
			return i2c_status;
		
		I2C_Stop();
		
		i2c_status = I2C_Start();
		if(i2c_status != I2C_OK) 
			return i2c_status;
		
		i2c_status = I2C_SendAddress(SSD1306_ADDRESS);
		if(i2c_status != I2C_OK) 
			return i2c_status;
		
		i2c_status = I2C_WriteByte(SSD1306_CONTROL_DATA);
		if(i2c_status != I2C_OK) 
			return i2c_status;
		
		for(uint8_t col = 0; col < SSD1306_WIDTH; col++) {
			i2c_status = I2C_WriteByte(frame_buffer[page][col]);
			if(i2c_status != I2C_OK) 
				return i2c_status;
		}
		
		I2C_Stop();
	}
	return i2c_status;
}

SSD1306_Status_t SSD1306_DrawPixel(SSD1306_Position_t position, bool state){
	if(position.x >= SSD1306_WIDTH || position.y >= SSD1306_HEIGHT)
		return SSD1306_ERROR_POSITION;
	
	uint8_t page = position.y / 8U;
	uint8_t bit = position.y % 8U;
	
	if(state == true)
		frame_buffer[page][position.x] |= (uint8_t)(1U << bit);
	else
		frame_buffer[page][position.x] &= ~(uint8_t)(1U << bit);

	return SSD1306_OK;
}

SSD1306_Status_t SSD1306_DrawOrthogonalLine(SSD1306_Position_t start, SSD1306_Position_t end, bool state){
	if(start.x >= SSD1306_WIDTH || start.y >= SSD1306_HEIGHT)
		return SSD1306_ERROR_POSITION;
	
	if(end.x >= SSD1306_WIDTH || end.y >= SSD1306_HEIGHT)
		return SSD1306_ERROR_POSITION;
	
	if(((int16_t)start.x - (int16_t)end.x) >= (int16_t)SSD1306_WIDTH)
		return SSD1306_ERROR_SIZE;
	
	if(((int16_t)start.y - (int16_t)end.y) >= (int16_t)SSD1306_HEIGHT)
		return SSD1306_ERROR_SIZE;
	
	if(start.x == end.x && start.y == end.y)
		return SSD1306_DrawPixel(start, state);
	
	uint8_t temp;
	SSD1306_Position_t current;
	SSD1306_Status_t status;
	
	// Horizontal line
	if (start.y == end.y) {
		if(start.x > end.x){
			// swap
			temp = start.x;
			start.x = end.x;
			end.x = temp;
		}
		current.y = start.y;
		
		for (current.x = start.x; current.x <= end.x; current.x++){
			status = SSD1306_DrawPixel(current, state); 
			if(status != SSD1306_OK) return status;
		}
		return SSD1306_OK;
	}
	
	// Vertical line
	if (start.x == end.x) {
		if(start.y > end.y){
			// swap
			temp = start.y;
			start.y = end.y;
			end.y = temp;
		}
		current.x = start.x;
		for (current.y = start.y; current.y <= end.y; current.y++){
			status = SSD1306_DrawPixel(current, state); 
			if(status != SSD1306_OK) return status;
		}	
		return SSD1306_OK;
	}
	
	return SSD1306_ERROR_DIRECTION;
}

static SSD1306_Status_t SSD1306_DrawSegmentA(SSD1306_Position_t pos, SSD1306_Size_t size, bool state){
	SSD1306_Position_t start = {pos.x, pos.y};
	SSD1306_Position_t end = {pos.x + size.width, pos.y};
	return SSD1306_DrawOrthogonalLine(start, end, state);
}

static SSD1306_Status_t SSD1306_DrawSegmentB(SSD1306_Position_t pos, SSD1306_Size_t size, bool state){
	SSD1306_Position_t start = {pos.x + size.width, pos.y};
	SSD1306_Position_t end = {pos.x + size.width, pos.y + size.height / 2};
	return SSD1306_DrawOrthogonalLine(start, end, state);
}

static SSD1306_Status_t SSD1306_DrawSegmentC(SSD1306_Position_t pos, SSD1306_Size_t size, bool state){
	SSD1306_Position_t start = {pos.x + size.width, pos.y + size.height / 2};
	SSD1306_Position_t end = {pos.x + size.width, pos.y + size.height};
	return SSD1306_DrawOrthogonalLine(start, end, state);
}

static SSD1306_Status_t SSD1306_DrawSegmentD(SSD1306_Position_t pos, SSD1306_Size_t size, bool state){
	SSD1306_Position_t start = {pos.x + size.width, pos.y + size.height};
	SSD1306_Position_t end = {pos.x, pos.y + size.height};
	return SSD1306_DrawOrthogonalLine(start, end, state);
}

static SSD1306_Status_t SSD1306_DrawSegmentE(SSD1306_Position_t pos, SSD1306_Size_t size, bool state){
	SSD1306_Position_t start = {pos.x, pos.y + size.height};
	SSD1306_Position_t end = {pos.x, pos.y + size.height / 2};
	return SSD1306_DrawOrthogonalLine(start, end, state);
}

static SSD1306_Status_t SSD1306_DrawSegmentF(SSD1306_Position_t pos, SSD1306_Size_t size, bool state){
	SSD1306_Position_t start = {pos.x, pos.y + size.height / 2};
	SSD1306_Position_t end = {pos.x, pos.y};
	return SSD1306_DrawOrthogonalLine(start, end, state);
}

static SSD1306_Status_t SSD1306_DrawSegmentG(SSD1306_Position_t pos, SSD1306_Size_t size, bool state){
	SSD1306_Position_t start = {pos.x, pos.y + size.height / 2};
	SSD1306_Position_t end = {pos.x + size.width, pos.y + + size.height / 2};
	return SSD1306_DrawOrthogonalLine(start, end, state);
}

SSD1306_Status_t SSD1306_DrawDigit(SSD1306_Position_t pos, SSD1306_Size_t size, uint8_t digit){
	SSD1306_Status_t status = SSD1306_OK;
	switch(digit){
		case 0:
			status = SSD1306_DrawSegmentG(pos, size, false); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentA(pos, size, true ); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentB(pos, size, true ); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentC(pos, size, true ); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentD(pos, size, true ); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentE(pos, size, true ); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentF(pos, size, true ); if(status != SSD1306_OK) return status;
			break;
		case 1:
			status = SSD1306_DrawSegmentA(pos, size, false); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentD(pos, size, false); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentE(pos, size, false); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentF(pos, size, false); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentG(pos, size, false); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentB(pos, size, true ); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentC(pos, size, true ); if(status != SSD1306_OK) return status;
			break;
		case 2:
			status = SSD1306_DrawSegmentF(pos, size, false); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentC(pos, size, false); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentA(pos, size, true ); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentB(pos, size, true ); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentD(pos, size, true ); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentE(pos, size, true ); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentG(pos, size, true ); if(status != SSD1306_OK) return status;
			break;
		case 3:
			status = SSD1306_DrawSegmentE(pos, size, false); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentF(pos, size, false); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentA(pos, size, true ); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentB(pos, size, true ); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentC(pos, size, true ); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentD(pos, size, true ); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentG(pos, size, true ); if(status != SSD1306_OK) return status;
			break;
		case 4:
			status = SSD1306_DrawSegmentD(pos, size, false); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentE(pos, size, false); if(status != SSD1306_OK) return status;			
			status = SSD1306_DrawSegmentA(pos, size, false); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentB(pos, size, true ); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentC(pos, size, true ); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentF(pos, size, true ); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentG(pos, size, true ); if(status != SSD1306_OK) return status;
			break;
		case 5:
			status = SSD1306_DrawSegmentE(pos, size, false); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentB(pos, size, false); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentA(pos, size, true ); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentC(pos, size, true ); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentD(pos, size, true ); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentF(pos, size, true ); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentG(pos, size, true ); if(status != SSD1306_OK) return status;
			break;
		case 6:
			status = SSD1306_DrawSegmentB(pos, size, false); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentA(pos, size, true ); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentC(pos, size, true ); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentD(pos, size, true ); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentE(pos, size, true ); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentF(pos, size, true ); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentG(pos, size, true ); if(status != SSD1306_OK) return status;
			break;
		case 7:
			status = SSD1306_DrawSegmentD(pos, size, false); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentE(pos, size, false); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentF(pos, size, false); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentG(pos, size, false); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentA(pos, size, true ); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentB(pos, size, true ); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentC(pos, size, true ); if(status != SSD1306_OK) return status;
			break;
		case 8:
			status = SSD1306_DrawSegmentA(pos, size, true); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentB(pos, size, true); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentC(pos, size, true); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentD(pos, size, true); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentE(pos, size, true); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentF(pos, size, true); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentG(pos, size, true); if(status != SSD1306_OK) return status;
			break;
		case 9:
			status = SSD1306_DrawSegmentE(pos, size, false); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentA(pos, size, true ); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentB(pos, size, true ); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentC(pos, size, true ); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentD(pos, size, true ); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentF(pos, size, true ); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentG(pos, size, true ); if(status != SSD1306_OK) return status;
			break;
		case 10:
			status = SSD1306_DrawSegmentA(pos, size, false); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentB(pos, size, false); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentC(pos, size, false); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentD(pos, size, false); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentE(pos, size, false); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentF(pos, size, false); if(status != SSD1306_OK) return status;
			status = SSD1306_DrawSegmentG(pos, size, false); if(status != SSD1306_OK) return status;
			break;
		default:
			return SSD1306_ERROR_VALUE;
	}
	return SSD1306_OK;
}

// TODO: add min_digits processing
SSD1306_Status_t SSD1306_DrawNumber(SSD1306_Position_t pos, SSD1306_Number_t number) {
	uint8_t digits[10];
	uint8_t count = 0;
	
	// height value is out of boundaries
	if((pos.y + number.size.height) > SSD1306_HEIGHT)
		return SSD1306_ERROR_SIZE;	

	// width value is out of boundaries
	if((pos.x + number.min_digits * (number.size.width + number.gap) - number.gap) >= SSD1306_WIDTH)
		return SSD1306_ERROR_OVERFLOW;
	
	uint32_t limit = 1;
	for(uint8_t i = 0; i < number.min_digits; i++)
		limit *= 10;
	
	// Cannot be more then limit value
	if(limit <= number.value)
		return SSD1306_ERROR_VALUE;
	
	// Parse number to array of digits
	do {
		digits[count] = number.value % 10U;
		number.value /= 10U;
		count++;
	} while(number.value != 0);

	uint8_t	zeros = (number.min_digits) - count;
	
	SSD1306_Status_t status = SSD1306_OK;
	
	for (uint8_t i = 0; i < zeros; i++) {
		status = SSD1306_DrawDigit(pos, number.size, 0);
		if(status != SSD1306_OK) return status;
		
		pos.x += number.size.width + number.gap;
	}
	
	for (int8_t i = (int8_t)count - 1; i >= 0; i--){
		status = SSD1306_DrawDigit(pos, number.size, digits[i]);
		if (status != SSD1306_OK) return status;
		
		// move offset
		pos.x += number.size.width + number.gap;
	}
	return status;
}

SSD1306_Status_t SSD1306_DrawRectangle(SSD1306_Position_t pos, SSD1306_Size_t size, bool fill){
	SSD1306_Status_t status = SSD1306_OK;
	
	SSD1306_Position_t left_up = pos;
	SSD1306_Position_t left_down = {pos.x, pos.y + size.height};
	SSD1306_Position_t right_up = {pos.x + size.width, pos.y};
	SSD1306_Position_t right_down = {pos.x + size.width, pos.y + size.height};
	
	// draw first line
	status = SSD1306_DrawOrthogonalLine(left_up, right_up, true);
	if (status != SSD1306_OK){
		return status; 
	}
	// draw second line
	status = SSD1306_DrawOrthogonalLine(right_up, right_down, true);
	if (status != SSD1306_OK){
		return status; 
	}	
	// draw third line
	status = SSD1306_DrawOrthogonalLine(right_down, left_down, true);
	if (status != SSD1306_OK){
		return status; 
	}		
	// draw fourth line
	status = SSD1306_DrawOrthogonalLine(left_down, left_up, true);
	if (status != SSD1306_OK){
		return status; 
	}		
	
	if(fill) {
		// fill background 
		while(size.height >= 2 && size.width >= 2){
			pos.x += 1; pos.y += 1;
			size.height -= 2; size.width -= 2;
			status = SSD1306_DrawRectangle(pos, size, false);
			if (status != SSD1306_OK){
				return status; 
			}	
		}
	}
	
	return SSD1306_OK;
}
