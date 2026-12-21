/*宣告驅動信號陣列*/
#include	<reg51.h>
#define SEGP  P0
#define SCANP  P1
char code TAB[10]={ 0xc0, 0xf9, 0xa4, 0xb0, 0x99, 0x92, 0x83, 0xf8, 0x80, 0x98, 0xa0, 0x83, 0xa7, 0xa1, 0x84,
0x8e, 0xbf, 0x7f }; 

char disp[8]={ 2,0,1,6,0,1,2,3 }; // 宣告顯示資料

//=========================================
main()
{ 
	while(1) // while 迴圈開始
	{ 	char i,j; // 宣告變數i,j
		for(i=0;i<8;i++) // for 敘述開始
			{ SCANP=0xFF; // 關閉掃瞄線 (防殘影)
			   j=disp[7-i]; // 取出顯示數字
			  SEGP=TAB[j]; // 轉換成驅動信號，並輸出到SEGP
 			 SCANP=~(1<<i); // 輸出掃瞄信號
			delay1ms(1); // 延遲1ms
		} // 結束for 敘述
	} // 結束while 敘述
} // 主程式結束