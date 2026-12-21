/* ch6-3-2.c - 兩個外部中斷實驗 */
//==宣告區===================================
#include	<reg51.h>	//	定義8x51暫存器之標頭檔 
#define  LED	P1		//	定義LED接至Port 1
void delay1ms(int );	//	宣告延遲函數 
void left(int);			//	宣告單燈左移函數 
void right(int);		//	單燈右移函數開始 
//==主程式===================================
main()					//	主程式開始 
{	EA=EX0=EX1=1;		//	啟用INT 0,INT 1中斷 
	IT0=IT1=1;			//	設定負緣觸發 
//	PX0=1;				//	設定INT 0具有最高優先權 
//	PX1=1;				//	設定INT 1具有最高優先權 
	LED=0;				//	初值=0000 0000,八燈全亮 	
	while(1)			//	無窮迴圈,程式一直跑 
	{	delay1ms(250);	//	延遲250 1m=0.25s 
		LED=~LED;		//	LED反相 
	}					//	while迴圈結束 
}						//	主程式結束 
/* INT 0的中斷副程式 - 單燈左移3圈 */
void my_int0(void) interrupt 0	//	INT0 中斷副程式開始 
{	unsigned saveLED=LED;	//	儲存中斷前LED狀態 
	left(3);				//	單燈左移3圈 
	LED=saveLED;			//	寫回中斷前LED狀態 
}							//	結束INT0 中斷副程式 
/* INT 1的中斷副程式 - 單燈右移3圈 */
void my_int1(void) interrupt 2	//	INT1 中斷副程式開始 
{	unsigned saveLED=LED;	//	儲存中斷前LED狀態 
	right(3);				//	單燈右移3圈 
	LED=saveLED;			//	寫回中斷前LED狀態 
}							//	結束INT1 中斷副程式 
/* 延遲函數,延遲約x*1ms */
void delay1ms(int x)		//	延遲函數開始 
{	int i,j;				//	宣告整數變數i,j 
	for (i=0;i<x;i++)		//	計數x次,延遲x*1ms 
		for (j=0;j<120;j++);//	計數120次，延遲1ms 
}							//	延遲函數結束 
/* 單燈左移函數,執行x圈 */
void left(int x) 			//	單燈左移函數開始 
{	int i, j;				//	宣告變數i,j
	for(i=0;i<x;i++)		//	i迴圈,執行x圈 
	{	LED=0xFE;			//	初始狀態=1111 1110,最右燈亮 
		for(j=0;j<7;j++)	//	j迴圈,左移7次 
		{	delay1ms(250);	//	延遲250 1m=0.25s
			LED=(LED<<1)|0x01; 	//	左移1位後,LSB設為1
		}					//	j迴圈結束 
		delay1ms(250);		//	延遲250*1m=0.25s
	}						//	i迴圈結束*/
}							//	單燈左移函數結束 
/* 單燈右移函數,執行x圈 */
void right(int x) 			//	單燈右移函數開始 
{	int i, j;				//	宣告變數i,j
	for(i=0;i<x;i++)		//	i迴圈,執行x圈 
	{	LED=0x7F;			//	初始狀態=0111 1111
		for(j=0;j<7;j++)	//	j迴圈,右移7次 
		{	delay1ms(250);	//	延遲250*1m=0.25s
			LED=(LED>>1)|0x80; 	//	右移1位後,MSB設為1
		}					//	j迴圈結束 
		delay1ms(250);		//	延遲250*1m=0.25s
	}						//	i迴圈結束*/
}							//	單燈右移函數結束 
