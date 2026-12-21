/* TC74溫度控制實例演練(ch12-7-3.c) */
#include <reg51.h> 		// 載入暫存器之標頭檔 
#include "I2C.h"	 	// 載入I2C函數 
/* 宣告驅動信號陣列 */
char code TAB[12]={	0xc0, 0xf9, 0xa4, 0xb0, 0x99,  	// 0～4
					0x92, 0x83, 0xf8, 0x80, 0x98,0xbf,0xFF };// 5～9,-,空白  
#define  SCANP	P2		// 定義七節顯示器掃瞄信號連接埠 
#define  SEG	P0		// 定義七節顯示器顯示信號連接埠 
#define  T_high	100		// 定義溫度上限 
#define  T_low	18		// 定義溫度下限 
sbit  buzzer=P3^7;		// 宣告蜂鳴器位置 
sbit  HIGH=P1^7;		// 宣告上限LED位置 
sbit  LOW=P1^0;			// 宣告下限LED位置 
char disp[4]={0, 0, 0, 0};	// 宣告顯示區陣列 
void delay500us(int x);	// 宣告延遲函數 
void beep(char x);		// 宣告嗶聲函數 
char scan=0;			// 掃瞄信號 
/*宣告T1掃瞄相關宣告*/
#define  count_M2   250	// T1(mode 2)之計量值,0.25ms
#define  TH_M2  (256-count_M2)	// T1(mode 2)自動載入計量 
#define  TL_M2  (256-count_M2) 	// T1(mode 2)計數量 
char count_T1=0;		// 計算 T1中斷次數 	
main()					// 主程式 
{	char  x=0; 			// 溫度變數 
	EA=ET1=1;			// 啟用T1中斷 
	TMOD=0x21;			// T1採mode 2、T0採mode 1
	TH1=TH_M2; TL1=TL_M2; 	// 設置T1自動載入值、計數量 
	TR1=1;				// 啟動T1
	HIGH=LOW=1;			// 關閉LED
	while(1)
	{	x=I2C_read_random(TC74,RTR);	// 讀取TC74之溫度  
		if(x<=T_low) LOW=0; 			// 判斷目前溫度是否低於溫度下限，以切換LED
		else LOW=1;
		// 判斷目前溫度是否低於溫度上限，以切換LED與蜂鳴器 
		if(x>=T_high)	// 是否達到溫度上限？ 
		{	HIGH=0;		// 溫度上限 LED 亮 
			beep(2);	// 嗶兩聲 
		} 
		else HIGH=1;	// 關閉溫度上限 LED
		if(x<0) 		// 處理零下溫度 
		{	x=~x; 		// 取補數 
			disp[2]=10; // 百位數放置負號 
		}
		else  
		{	disp[2]= (x/100)%10;		// 百位數 
			if(disp[2]==0) disp[2]=11; 	// 消除前置0
		}
		disp[1]=(x/10)%10; 	// 十位數 
		disp[0]=x%10; 		// 個位數 
		delay500us(500); 	// 暫停0.25秒 
	}
}							// 主程式結束 
//===T1中斷副程式 - 掃瞄 ===========================
void T1_1ms(void) interrupt 3	// T1中斷副程式開始 
{	if (++count_T1==4)			// 若中斷8次,即0.25mx4=1ms
	{	count_T1=0;				// 重新計次 
		SEG=0xff;				// 關閉7段顯示器 
		SCANP=~(1<<scan);		// 輸出掃瞄信號 
		SEG=TAB[disp[scan]];	// 輸出顯示信號 
		if (++scan==3) scan=0;	// 若超過百位數,顯示個位 	
	}							// 結束if判斷(中斷4次)
}								// T1中斷副程式結束 
//====延遲函數====
void delay500us(int x)
{	int i,j;					// 宣告變數 
	for(i=0;i<x;i++)			// 外迴圈 
		for(j=0;j<60;j++);		// 內迴圈 
}								// 延遲函數結束 
//====嗶聲函數====
void beep(char x)
{	char i,j;					// 宣告變數 
	for(i=0;i<x;i++)			// 外迴圈 
	{	for(j=0;j<100;j++)		// 內迴圈 
		{	buzzer=0;delay500us(1);	// 吸 
			buzzer=1;delay500us(1); // 放 
		} 
		delay500us(200);		// 靜音 
	}
}								// 嗶聲函數結束 
// ================ 程式結束 =======================
