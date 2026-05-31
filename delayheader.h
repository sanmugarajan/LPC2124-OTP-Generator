#include<LPC21XX.H>
void delay_sec(unsigned int);
void delay_ms(unsigned int);
void delay_sec(unsigned int sec)
{
  T0PR  = 15000000-1;//Assign prescale value to PR
  T0TCR = 0X01;//Enable the count registers(T0PC,T0TC)
  while(T0TC<sec);//Waiting for 2 seconds
	T0TCR = 0X03;//Reset the count registers
  T0TCR = 0x00;//Disable the count registers		
}

void delay_ms(unsigned int ms)
{
  T0PR  = 15000-1;//Assign prescale value to PR
  T0TCR = 0X01;//Enable the count registers(T0PC,T0TC)
  while(T0TC<ms);//Waiting for milliseconds
	T0TCR = 0X03;//Reset the count registers
  T0TCR = 0x00;//Disable the count registers		
}
