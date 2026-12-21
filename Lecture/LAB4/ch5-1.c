#include <reg51.h>
#define KEYP P2 // 定義按鍵連接到Port 2
#define SEGP P0 // 定義七節顯示器連接到Port 0

char code TAB[]={ 0xc0, 0xf9, 0xa4, 0xb0, 0x99, // 數字0-4
0x92, 0x82, 0xf8, 0x80, 0x98, // 數字5-9
0xa0, 0x83, 0xa7, 0xa1, 0x84, // 字母a-e(10-14)
0x8e, 0xbf, 0x7f }; // 字母F(15),負號(-),小數點(.)

char scan[4]={ 0xef, 0xdf ,0xbf ,0x7f }; // 七節顯示器及鍵盤之掃瞄碼
void keyScan(void);
void  beep(char x);		//	宣告嗶聲函數 
void  delay1ms(int x);//	宣告0.5ms延遲函數 

char disp= 17; // 顯示dot

main  ()  {
     while (1)  KeyScan();
} 
void keyScan(void) // 掃瞄函數開始
{ 	char col,row; // 宣告變數(col:行,row:列)
	char rowkey,kcode; // 宣告變數(rowkey:列鍵值,kcode:按鍵碼)
	for(col=0;col<4;col++) // for 迴圈,掃瞄第col 行
	   {	KEGP = 0xFF; // 關閉七節顯示器(防殘影)
		KEYP = scan[col]; // 高4 位輸出掃瞄信號,低4 位元規劃為輸入埠
		SEGP = TAB[disp]; // 七節顯示器開啟顯示
		rowkey= ~KEYP & 0x0F;
		// 讀入KEYP 低4 位，反相再清除高4 位求出列鍵值
		if(rowkey != 0) // 若有按鍵
		{ 	if(rowkey == 0x01) row=0; // 若第0 列被按下
			else if(rowkey == 0x02) row=1; // 若第1 列被按下
			else if(rowkey == 0x04) row=2; // 若第2 列被按下
			else if(rowkey == 0x08) row=3; // 若第3 列被按下
			kcode = 4 * col + row; // 計算鍵值
			disp=kcode; // 鍵值存顯示暫存器
			beep(1); // 嗶一聲
			while(rowkey != 0) // 若按鈕未放開
				rowkey=~KEYP & 0x0F; // 重新讀取列鍵值
		} // if 敘述(有按鍵時)結束
		delay1ms(1); // 延遲1ms
	} // for 迴圈結束(行掃瞄)
} // 掃瞄函數keyScan 結束
