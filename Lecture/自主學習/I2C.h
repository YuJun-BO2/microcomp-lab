// ======== I2C.H =======
#include<intrins.h>
sbit  SDA=P3^3;
sbit  SCL=P3^4;
#define  uchar  unsigned char 
#define  waiting4us();  {_nop_();_nop_();_nop_();_nop_();}	//4us
#define  EEPROM 0xa0 
#define  TC74  0x90  		// TC74A0~TC74A7 0x90~0x97 (write/ Read|1)
#define  RTR  0				// TC74之溫度暫存器 
void  I2C_start();
void  I2C_stop();
uchar  I2C_receive_byte();
bit  I2C_send_byte(uchar dat);
uchar  I2C_read_current(uchar Device);
uchar  I2C_read_random(uchar Device, uchar addr);
//=== 產生開始狀態 =========================
void I2C_start()
{	SDA=1;SCL=1;waiting4us();	//4us
	SDA=0;waiting4us();			//4us
	SCL=0;
}
//=== 產生結束狀態 =========================
void I2C_stop() 
{	SDA=0;waiting4us();			//4us
	SCL=1;waiting4us();			//4us
	SDA=1;
}
//=== 接收8位元 =========================
uchar I2C_receive_byte()
{	uchar i,dat;
	for(i=0;i<8;i++)
	{	SCL=1;
		dat<<=1; 	
		dat|=SDA; 
		SCL=0;
	}
	return(dat);
}
//=== 傳送8位元 =========================
bit I2C_send_byte(uchar  dat) 
{	uchar i;
	bit Ack;
	for(i=0;i<8;i++)
	{	SDA=(bit)(dat & 0x80);
		_nop_();
		SCL=1;waiting4us();
		SCL=0;
		dat<<=1;
	}
	SDA=1;waiting4us();	// 釋放I2C匯流排
	SCL=1;waiting4us();	// rising edge
	Ack=SDA;			//ACK
	SCL=0;
	return Ack;
}
//===== 讀取目前位址資料 =====
uchar I2C_read_current(uchar  Device)
{	uchar  dat;
	I2C_start();
	I2C_send_byte(Device|1);
	dat=I2C_receive_byte();
	I2C_stop();
	return  dat;
}
//===== 讀取指定位址資料 =====
uchar I2C_read_random(uchar Device, uchar addr)
{	I2C_start();
	I2C_send_byte(Device);
	I2C_send_byte(addr);
	return(I2C_read_current(Device));
}
