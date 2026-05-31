#include<lpc21xx.h>
#include "delayheader.h"
#define lcd 0xff<<4
#define rs 1<<2
#define e 1<<3

void lcd_init(void);
void lcd_cmd(char);
void lcd_data(char);
void lcd_str(char*);
void lcd_inte(unsigned int );

void lcd_init(void)
{
	PINSEL0|=0;
	IODIR0|=lcd|rs|e;
	lcd_cmd(0X01);
	lcd_cmd(0X02);
	lcd_cmd(0X0C);
	lcd_cmd(0X38);
}
void lcd_cmd(char c)
{
	IOCLR0|=lcd;
	IOSET0|=c<<4;
	IOCLR0|=rs;
	IOSET0|=e;
	delay_ms(2);
	IOCLR0|=e;
}
void lcd_data(char d)
{
	IOCLR0|=lcd;
	IOSET0|=d<<4;
	IOSET0|=rs;
	IOSET0|=e;
	delay_ms(2);
	IOCLR0|=e;
}

void lcd_str(char *a)
{
	int i;
		// print string
		for(i = 0; a[i]; i++)
		{
			if(i==16)
				lcd_cmd(0xC0);
			U0THR=a[i];
			lcd_data(a[i]);
		}
}
void lcd_inte(unsigned int n)
{
	char a[50];
	int i=0;
	lcd_cmd(0X1);
	lcd_str("OTP: ");
	lcd_cmd(0X85);//shift the cursor to 5th position
	if(n==0)
		lcd_data('0');
	else
	{
		while(n>0)
		{
			a[i++]=n%10;
			n=n/10;
		}
		for(--i;i>=0;i--)
		{
			U0THR=(a[i]+'0');
			lcd_data(a[i]+'0');
		}
	}
}
