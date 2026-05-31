#include<lpc21xx.h>
#include"ASS3_LCD.c"
void uart_conf(void);
unsigned int OTP;
void non_vect_ext_int(void)__irq
{
	EXTINT=0X1;
	delay_ms(20);//avoid switch bounce
	OTP=T1PC;
	if(OTP>=100000)//to print 6digit otp
	{
		lcd_inte(OTP);
		while((U0LSR & (1<<5)) == 0);
		U0THR='\r';
		while((U0LSR & (1<<5)) == 0);
		U0THR='\n';
	}
	VICVectAddr=0;
}
int main()
{
	lcd_init();
	uart_conf();
	T1PR=1000000-1;
	T1TCR=0X1;
	PINSEL1|=0X1;
	VICIntSelect=0;
	VICDefVectAddr=(unsigned long)non_vect_ext_int;
	EXTMODE=1;
	EXTPOLAR=0;
	VICIntEnable=1<<14;
	while(1);
}
void uart_conf(void)
{
	PINSEL0|=0X5;
	U0LCR=0X83;
	U0DLL=97;
	U0DLM=0;
	U0LCR=0X03;
}
