/* ch3-3-1.c - 蜂鳴器實驗程式  */
//==宣告區====================================
#include  <reg51.h>				// 包含8051暫存器之標頭檔 
sbit buzzer = P3^7 ;			// 宣告蜂鳴器的位置為Port 3之bit 7
void delay500us(int x);			// 宣告解析度為0.5ms之延遲函數 
void pulse_BZ(int count, int TH, int TL);	// 宣告蜂鳴器發聲函數 
//==主程式====================================
main()							// 主程式開始 
{	while(1)					// 無窮迴圈,程式一直跑 
	{	pulse_BZ(100,1,1);	
		// 蜂鳴器發聲100 (0.5m+0.5m)=0.1s
		delay500us(1000);		// 延遲1000 0.5m=0.5秒 
	}							// while迴圈結束 
}								// 主程式結束 
/* 延遲函數開始,延遲x 0.5ms */ 
void delay500us(int x)				// 延遲函數開始 
{	int i,j;						// 宣告整數變數i,j
	for (i=0;i<x;i++)				// 計數x次,延遲約x 0.5ms 
		for (j=0;j<60;j++);			// 計數60次，延遲約0.5ms 
}									// 延遲函數結束 
/* 蜂鳴器發聲函數,count=計數次數,TH=高態時間,TL=低態時間 */
void pulse_BZ(int count,int TH,int TL)	// 蜂鳴器發聲函數開始 
{	int i;							// 宣告整數變數i
	for(i=0;i<count;i++)			// 計數count次 
	{	buzzer=0;					// 輸出低態(低態驅動)
		delay500us(TL);				// 延遲TL 0.5ms 
		buzzer=1;					// 輸出高態 
		delay500us(TH);				// 延遲TH 0.5ms 
	}								// for迴圈結束 
}								// 蜂鳴器發聲函數結束 
