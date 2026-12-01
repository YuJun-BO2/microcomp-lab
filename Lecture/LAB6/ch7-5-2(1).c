/* ch7-5-2.c - 計時器實驗2-中斷方式-高低4位元交互閃爍  */
//==宣告區================================
#include	<reg51.h>		// 定義8x51暫存器之標頭檔 
#define	LED	P1				// 定義LED接至P1
#define	count	50000		//	T0(mode 1)之計量值,約0.05秒 
#define  	TH_M1 (65536-count)/256	//	T0(mode 1)計量高8位元 
#define  	TL_M1 (65536-count)%256	//	T0(mode 1)計量低8位元 
int  IntCount=0;	// 宣告IntCount變數,計算T0中斷次數 
//==主程式================================
main()				// 主程式開始 
{	IE=0x82;		// 啟用T0中斷 
	TMOD =1;		// 設定T0為mode 1
	TH0=TH_M1; TL0=TL_M1;// 設置T0計數量高8位元、低8位元  
	TR0=1;			// 啟動T0
	LED=0xF0;		// LED初值=1111 0000,右4燈亮 
	while(1);		// 無窮迴圈，程式停滯 
}					// 主程式結束 
//== T0中斷副程式- 每中斷5次,LED反相 ================
void  timer0(void)  interrupt  1	//	T0中斷副程式開始 
{	TH0=TH_M1; TL0=TL_M1;	// 重填計數量 
	if (++IntCount==5)		// 若T0已中斷5次數 
	{	IntCount=0;			// 重新計次 
		LED^=0xff;			// 輸出相反 
	}			// if敘述結束 
}				// T0中斷副程式 
