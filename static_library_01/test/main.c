/*
 * test.c
 *
 * Created: 9.11.2025 10:58:40
 * Author : Soner
 */ 

#include <avr/io.h>
#include "../sa/uart_sa.h"
#include "test_sa.h"

typedef enum{
	DATA_FORMAT_ABCD = 0,
	DATA_FORMAT_CDAB,
	DATA_FORMAT_DCBA,
	DATA_FORMAT_BADC
}data_format_t;

/*
typedef uint8_t data_format_t;
#define DATA_FORMAT_ABCD	0
#define DATA_FORMAT_CDAB	1
#define DATA_FORMAT_DCBA	2
#define DATA_FORMAT_BADC	3
*/

u16Data_t speed;
uint8_t speedArr[2];

void getU8DataArray(u16Data_t* data, data_format_t dataFormat, uint8_t* targetArray){

	switch(dataFormat){
		case DATA_FORMAT_ABCD:
			targetArray[0] = data->high;
			targetArray[1] = data->low;
			break;
			
		case DATA_FORMAT_CDAB:
			targetArray[0] = data->low;
			targetArray[1] = data->high;
			break;
			
		case DATA_FORMAT_DCBA:
			targetArray[0] = (targetArray[0] & 0x0F) |
								((data->lowByte_lowNibble & 0xF) << 4);
			targetArray[0] = (targetArray[0] & 0xF0) |
								(data->lowByte_highNibble  & 0xF);
			targetArray[1] = (targetArray[1] & 0x0F) |
								((data->highByte_lowNibble & 0xF) << 4);
			targetArray[1] = (targetArray[1] & 0xF0) |
								(data->highByte_highNibble & 0xF);
			break;
			
		case DATA_FORMAT_BADC:
			targetArray[0] = (targetArray[0] & 0x0F) |
								((data->highByte_lowNibble & 0xF) << 4);
			targetArray[0] = (targetArray[0] & 0xF0) |
								(data->highByte_highNibble & 0xF);
			targetArray[1] = (targetArray[1] & 0x0F) |
								((data->lowByte_lowNibble & 0xF) << 4);
			targetArray[1] = (targetArray[1] & 0xF0) |
								(data->lowByte_highNibble  & 0xF);
			break;
			
	}
	
}

//Modbus Test...
uint16_t modbus_crc16(const uint8_t* data, uint8_t len){
	uint16_t crc = 0xFFFF;
	for(uint8_t i = 0; i < len; i++){
		crc ^= data[i];
		for(uint8_t j = 0; j < 8; j++){
			if(crc & 1)
			crc = (crc >> 1) ^ 0xA001;
			else
			crc >>= 1;
		}
	}
	return crc;
}

void modbus_pack_16bit(uint8_t* buf, uint16_t value){
	buf[0] = (value >> 8) & 0xFF;  // High byte
	buf[1] = value & 0xFF;         // Low byte
}

void modbus_pack_32bit(uint8_t* buf, uint32_t value){
	buf[0] = (value >> 24) & 0xFF;  // High high
	buf[1] = (value >> 16) & 0xFF;
	buf[2] = (value >> 8)  & 0xFF;
	buf[3] = value & 0xFF;          // Low low
}

void modbus_write_holding_register(uint16_t reg_addr, uint16_t value){
	uint8_t frame[8];
	
	frame[0] = 0x01;				// Slave ID
	frame[1] = 0x06;				// Function: Write Single Register
	frame[2] = reg_addr >> 8;		// Register address high
	frame[3] = reg_addr & 0xFF;		// Register address low
	frame[4] = value >> 8;			// Value high ? MODBUS BIG-ENDIAN
	frame[5] = value & 0xFF;		// Value low
	
	uint16_t crc = modbus_crc16(frame, 6);
	frame[6] = crc & 0xFF;
	frame[7] = crc >> 8;
	
	//usart_send(frame, 8);  // UART'a gönder
	printf("[S ID] [Func] [Reg addr hi] [Reg addr lo] [Val hi] [Val lo] [CRC lo] [CRC hi]\n");
	printf("[0x%02X] [0x%02X] [    0x%02X   ] [    0x%02X   ] [ 0x%02X ] [ 0x%02X ] [ 0x%02X ] [ 0x%02X ]\n", 
	frame[0], frame[1], frame[2], frame[3], 
	frame[4], frame[5], frame[6], frame[7]);
}


int main(void){
	
	uart_init(UART_BAUD_RATE);
	
	speed.data = 43981;
	
	//Data Format Test
	uint8_t dataArr[2];
	printf("BaudRate: %d\n\n", UART_BAUD_RATE);
	printf("Data Format Test:\n");
	getU8DataArray(&speed, DATA_FORMAT_ABCD, dataArr);
	printf("Data: %u - [ 0x%02X ] [ 0x%02X ] - Byte Order: ABCD\n", speed.data, dataArr[0], dataArr[1]);
	
	getU8DataArray(&speed, DATA_FORMAT_CDAB, dataArr);
	printf("Data: %u - [ 0x%02X ] [ 0x%02X ] - Byte Order: CDAB\n", speed.data, dataArr[0], dataArr[1]);
	
	getU8DataArray(&speed, DATA_FORMAT_DCBA, dataArr);
	printf("Data: %u - [ 0x%02X ] [ 0x%02X ] - Byte Order: DCBA\n", speed.data, dataArr[0], dataArr[1]);
	
	getU8DataArray(&speed, DATA_FORMAT_BADC, dataArr);
	printf("Data: %u - [ 0x%02X ] [ 0x%02X ] - Byte Order: BADC\n", speed.data, dataArr[0], dataArr[1]);
	
	printf("\nModbus Frame Test:\n");
	modbus_write_holding_register(0x0001, speed.data);
	
	while(1){
		//modbus_write_holding_register(0x0001, speed.data);
	}

}

