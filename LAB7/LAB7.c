/* ch7-5-4.c - 碼表實驗 -PB0:開始/暫停 PB1:歸零  */
//==宣告區================================
#include <reg51.h> // 定義8x51暫存器之標頭檔
#define SEGP P0	   // 定義七節顯示器接至Port 0
#define SCANP P1   // 七段顯示器掃描線 P1.0-P1.3
#define KEY_SCAN P2
#define KEY P1     // P1.4-P1.7

sbit buzzer = P3 ^ 7;
sbit PB0 = P3 ^ 2; //	PB0按鈕接至P3^2(INT0)
sbit PB1 = P3 ^ 3; //	PB1按鈕接至P3^3(INT1)

/*宣告T0計時相關宣告*/
#define count_M1 50000				   //	T0(MODE 1)之計量值,0.05s
#define TH_M1 (65536 - count_M1) / 256 // T0(mode 1)計量高8位元
#define TL_M1 (65536 - count_M1) % 256 // T0(mode 1)計量低8位元
int count_T0 = 0;					   // 計算 T0中斷次數

/*宣告T1掃瞄相關宣告*/
#define count_M2 250		   // T1(mode 2)之計量值,0.25ms
#define TH_M2 (256 - count_M2) // T1(mode 2)自動載入計量
#define TL_M2 (256 - count_M2) // T1(mode 2)計數量
char count_T1 = 0;			   // 計算 T1中斷次數

/* 宣告七節顯示器驅動信號陣列(共陽) */
char code TAB[10] = {0xc0, 0xf9, 0xa4, 0xb0, 0x99,	// 數字0-4
					 0x92, 0x83, 0xf8, 0x80, 0x98}; // 數字5-9
char disp[4] = {0, 0, 0, 0};						// 宣告顯示區陣列初始顯示00

// Key input 變數宣告
char input[4] = {0, 0, 0, 0};
char inputing_now = 0;
char col = 0;

char kyscan[4] = {
	0xFE, // 1111 1110
	0xFD, // 1111 1101
	0xFB, // 1111 1011
	0xF7  // 1111 0111
};

/* 宣告基本變數 */
unsigned int seconds = 0; //
unsigned int minutes = 0; // 宣告分鐘數
unsigned int timer = 0;	  // 倒數計時(0.1)秒
char display_status = 0;  // 0:顯示目前計時, 1:顯示輸入
char scan = 0;			  // 宣告掃瞄信號
char buzzer_on = 0;		  // 蜂鳴器狀態
void delay_ms(unsigned int ms);
void update_display();
void keyScan();
void countdown_set(void);

//==主程式================================
main() // 主程式開始
{
	EA = EX0 = EX1 = ET0 = ET1 = 1; //	10001111,啟用INT0/1、T0/1中斷
	PT1 = 1;						// 設定T1優先
	TCON = 0x05;					// 設定INT0/1 採負緣觸發
	TMOD = 0x21;					//	0010 0001,T1採mode 2、T0採mode 1
	TH0 = TH_M1;
	TL0 = TL_M1; // 設置T0計數量高8位元、低8位元
	TR0 = 0;	 // 停止T0
	TH1 = TH_M2;
	TL1 = TL_M2; // 設置T1自動載入值、計數量
	TR1 = 1;	 // 啟動T1
	P3 = 0xFF;	 // 規劃PB0/PB1輸入
	while (1)
	{
		if (TR0 == 0)
		{
			countdown_set();
		}
	}
} // 主程式結束

//== T0中斷副程式- 計算並顯示秒數 ===================
void T0_1s(void) interrupt 1 //	T0中斷副程式開始
{
	TH0 = TH_M1;
	TL0 = TL_M1;		 // 設置T0計數量高8位元、低8位元
	if (++count_T0 == 2) // 若中斷2次,即0.05x2=0.1秒
	{
		count_T0 = 0;		  // 重新計次
		if (timer > 0)		  // 若倒數計時>0,則繼續倒數
			if (--timer == 0) // 如果倒數到0，則停止
			{
				// 可以添加一些提示音或顯示
				buzzer_on = 1; // 開啟蜂鳴器
				TR0 = 0;	   // 停止T0
			}
		if (++seconds == 600) // 若超過60秒
		{
			seconds = 0; // 秒數歸零,重新開始
			minutes++;
		}
	} //	if敘述結束(中斷20次)
	update_display();

} //	T0中斷副程式結束

void update_display()
{
	if (display_status == 0)
	{
		disp[3] = minutes % 10;		   // 填入千位數顯示區
		disp[2] = seconds / 100;	   // 填入百位數顯示區
		disp[1] = (seconds / 10) % 10; // 填入十位數顯示區
		disp[0] = seconds % 10;		   // 填入個位數顯示區
	}
	else
	{
		disp[3] = input[0]; // 填入千位數顯示區
		disp[2] = input[1]; // 填入百位數顯示區
		disp[1] = input[2]; // 填入十位數顯示區
		disp[0] = input[3]; // 填入個位數顯示區
	}
}

//===T1中斷副程式 - 掃瞄 ===========================
void T1_8ms(void) interrupt 3 // T1中斷副程式開始
{
	if (++count_T1 == 8) // 若中斷8次,即0.25mx8=2ms
	{
		count_T1 = 0;			// 重新計次
		SEGP = 0xFF;			// 關閉七節顯示器
		SCANP = ~(1 << scan);	// 輸出掃瞄信號
		SEGP = TAB[disp[scan]]; // 輸出顯示信號
		update_display();
		if (++scan == 4)
			scan = 0; // 若超過千位數,顯示個位
	} // 結束if判斷(中斷8次)
	if (buzzer_on)
	{
		buzzer = !buzzer; // 切換蜂鳴器電位
	}
} // T0中斷副程式結束

//==int0中斷副程式- 碼表之 開始/暫停 ==================
void int0_sw(void) interrupt 0 // int0中斷副程式開始
{
	delay_ms(20);
	if (PB0) // 再次讀取時已放開，忽略這次觸發
	{
		IE0 = 0;
		return;
	}

	if (!buzzer_on)
		TR0 = !TR0; // 切換T0為開始/暫停
	buzzer_on = 0;	// 關閉蜂鳴器
	buzzer = 0;		// 關閉蜂鳴器

	while (!PB0)
		;		  // 等待放開PB0
	delay_ms(20); // 等放開時的彈跳結束
	IE0 = 0;	  // 清除彈跳產生的負緣旗標
} // int 0中斷副程式結束
//==int 1中斷副程式 - 碼表歸零 =======================

void int1_RST(void) interrupt 2 //	int 1中斷副程式開始
{
	delay_ms(20);
	if (PB1) // 再次讀取時已放開，忽略這次觸發
	{
		IE1 = 0;
		return;
	}

	while (!PB1)
		;									   // 等待放開PB1
	delay_ms(20);							   // 等放開時的彈跳結束
	IE1 = 0;								   // 清除彈跳產生的負緣旗標
	seconds = 0;							   // 秒數歸零
	minutes = 0;							   // 分鐘數歸零
	timer = 0;								   // 倒數計時歸零
	disp[3] = disp[2] = disp[1] = disp[0] = 0; // 顯示
} // int 1中斷副程式結束

void delay_ms(unsigned int ms)
{
	unsigned int j;
	while (ms--)
		for (j = 0; j < 120; j++)
			;
}

void countdown_set()
{
	keyScan();
}

void keyScan()
{
	char anyKey = 0;
	char row;
	char rowkey;
	char kcode;

	// 選取一欄，讀取低四位的按鍵列訊號
	KEY_SCAN = kyscan[col];

	rowkey = ~KEY & 0xF0;

	if (rowkey != 0)
	{
		// 延遲消除按鍵彈跳，再判斷按下的列
		delay_ms(20);
		rowkey = ~KEY & 0xF0;
		display_status = 1; // 顯示輸入
		if (rowkey == 0x10)
			row = 0;
		else if (rowkey == 0x20)
			row = 1;
		else if (rowkey == 0x40)
			row = 2;
		else if (rowkey == 0x80)
			row = 3;
		else
		{
			col = (col + 1) % 4;
			return;
		}

		// 由列與欄換算鍵值，等待按鍵放開
		kcode = 4 * row + col;

		while (rowkey != 0)
		{
			rowkey = ~KEY & 0xF0;
			delay_ms(20);
		}

		if (kcode <= 9) // 數字鍵 0~9
		{
			if (inputing_now < 4)
			{
				input[inputing_now] = kcode;
				inputing_now++;
			}
			else // 已滿4位：往左推，丟掉最早輸入的
			{
				input[0] = input[1];
				input[1] = input[2];
				input[2] = input[3];
				input[3] = kcode;
			}
		}
		else if (kcode == 11) // B：退一位
		{
			if (inputing_now > 0)
			{
				inputing_now--;
				input[inputing_now] = 0;
			}
		}
		else if (kcode == 10) // A：設定Timer
		{
			// 設定Timer，將輸入的四位數轉換為倒數計時的秒數
			{
				timer = input[0] * 600U + input[1] * 100U + input[2] * 10U + input[3];
				input[0] = 0;
				input[1] = 0;
				input[2] = 0;
				input[3] = 0;
				inputing_now = 0;
				display_status = 0; // 顯示目前計時
			}
		}
		// 其他鍵 (C~F) 不處理
	}

	col = (col + 1) % 4;
}
