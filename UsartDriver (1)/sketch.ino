#include "USART.h"
void setup() {
  // put your setup code here, to run once:
  USART_config uart = 
  {
      .databit = usart_DataBits_8,
      .paritybit = usart_NoneParity,
      .stopbit = usart_StopBit_1,
      .BAURD_RATE = 9600
  };
  
  USART_init(USART0,&uart);
  USART_Tx(USART0,"Hello UNO Mega 2560 !");
}

void loop() {
  // put your main code here, to run repeatedly:

}
