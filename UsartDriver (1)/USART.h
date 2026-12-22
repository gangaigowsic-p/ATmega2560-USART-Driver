#ifndef USART_H
#define USART_H
#include <stdint.h>
/*usart DataBits on the frame*/
typedef enum{
  usart_DataBits_5 = 5,
  usart_DataBits_6 = 6,
  usart_DataBits_7 = 7,
  usart_DataBits_8 = 8,
  usart_DataBits_9 = 9
}USART_DataBits;

/*usart ParityBits on the frame*/
typedef enum{
  usart_EvenParity,
  usart_OddParity,
  usart_NoneParity
}USART_ParityBits;

/*usart StopBits on the frame*/
typedef enum{
  usart_StopBit_1,
   usart_StopBit_2
}USART_StopBits;

/*USART Register structure*/
typedef struct{
  volatile uint8_t UCSRxA;         //UCSRnA – USART Control and Status Register n A
  volatile uint8_t UCSRxB;         //UCSRnB – USART Control and Status Register n B
  volatile uint8_t UCSRxC;         //UCSRnC – USART Control and Status Register n C
  volatile uint8_t RESERVED0;      //RESERVED
  volatile uint8_t UBRRxL;         //USARTn Baud Rate Register Low Byte
  volatile uint8_t UBRRxH;         //USARTn Baud Rate Register High Byte
  volatile uint8_t UDRx;           //UDRn – USART I/O Data Register n
  volatile uint8_t RESERVED1;      //RESERVED
}USART_reg;

typedef struct{
      USART_DataBits databit;
      USART_ParityBits paritybit;
      USART_StopBits stopbit;
      int BAURD_RATE;
}USART_config;

/*Usart Register definition Macros*/
#define USART0 (USART_reg*)0xC0 // usart_reg*usart0 = (USART_reg*)0xC0
#define USART1 (USART_reg*)0xC8
#define USART2 (USART_reg*)0xD0
#define USART3 (USART_reg*)0x130

/*UCSRnA – USART Control and Status Register A Macros*/
#define USART_Rx_Complete         (1 << 7)
#define USART_Tx_Complete         (1 << 6)
#define USART_Data_Register_Empty (1 << 5)

/*UCSRnB – USART Control and Status Register n B Macros*/
#define Rx_Enable                 (1 << 4)
#define Tx_Enable                 (1 << 3)

/*UCSRnC – USART Control and Status Register n C Macros*/

//For Usart Operating Modes
#define Asynchronous_USART        (0b00 << 6)
#define Synchronous_USART         (0b01 << 6)
#define Master_SPI_USART          (0b11 << 6)

//For Parity Modes
#define USART_Parity_Disabled     (0b00 << 4)
#define USART_Parity_EvenParity   (0b10 << 4)
#define USART_Parity_OddParity    (0b11 << 4)

//For  Stop Bits
#define Stop_Bit_1                (0 << 3)
#define Stop_Bit_2                (1 << 3)

/*These are the function definition for the usart*/
void USART_init(USART_reg*usart,USART_config*config);
uint8_t USART_Rx(USART_reg*usart);
void USART_Tx(USART_reg*usart,uint8_t *data);

#endif