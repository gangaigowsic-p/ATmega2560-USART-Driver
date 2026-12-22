#include "USART.h"
/*This Function initilizes the usart*/
void USART_init(USART_reg*usart,USART_config*config)
{
  //To Set the Data Bits
  switch(config->databit)
  {
    case 5:
        usart->UCSRxC |= 0x00;
        usart->UCSRxB |= (0 << 2);
        break;
    case 6:
        usart->UCSRxC |= 0x02;
        usart->UCSRxB |= (0 << 2);
        break;
    case 7:
        usart->UCSRxC |= 0x04;
        usart->UCSRxB |= (0 << 2);
        break;
    case 8:
        usart->UCSRxC |= 0x06;
        usart->UCSRxB |= (0 << 2);
        break;
    default :
        break;
  }

  //To set the Parity Bit
  if(config->paritybit == 0)
  {
    usart->UCSRxC |= USART_Parity_EvenParity;
  }
  else if(config->paritybit == 1)
  {
    usart->UCSRxC |= USART_Parity_OddParity;
  }
  else if(config->paritybit == 2)
  {
    usart->UCSRxC |= USART_Parity_Disabled;
  }
  else{

  }

  //To set the Stop Bit
  if(config->stopbit == 0)
  {
    usart->UCSRxC |= Stop_Bit_1;
  }
  else if(config->stopbit == 1)
  {
    usart->UCSRxC |= Stop_Bit_2;
  }
  else{

  }

  //To set the Baurd Rate
  if(config->BAURD_RATE == 9600)
  {
    usart->UBRRxL |= 0x67;
    usart->UBRRxH |= 0x00;
  }
  else if(config->BAURD_RATE == 115200)
  {
    usart->UBRRxL |= 0x08;
    usart->UBRRxH |= 0x00;
  }
  else
  {
    
  }
}

/*This Function transimits the usart data*/
void USART_Tx(USART_reg*usart,uint8_t *data)
{
      while(*data)
      {
      usart->UCSRxB |= Tx_Enable;
      while(!(usart->UCSRxA & USART_Data_Register_Empty));
      usart->UDRx = *data;
      data++;
      }
      
}

/*This Function recives the usart data*/
uint8_t USART_Rx(USART_reg*usart)
{
  usart->UCSRxB |= Rx_Enable;
  while(!(usart->UCSRxA & USART_Rx_Complete)); 
  //while(!(usart->UCSRxA & USART_Data_Register_Empty));
  return usart->UDRx;
}

