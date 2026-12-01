/* ch7-5-2.c - 計時器實驗2-中斷方式-高低4位元交互閃爍 + INT0 跑馬燈 */
#include <reg51.h>
#define LED P1
#define count 50000
#define TH_M1 (65536 - count) / 256
#define TL_M1 (65536 - count) % 256

unsigned char IntCount = 0;    // T0 中斷次數
unsigned char Int0Count = 0;   // INT0 觸發次數

// 軟體延遲（約 1ms × ms，12MHz 石英振盪器，Keil C51）
// 因為在 INT0 中 T0 無法中斷，只能用軟體延遲
void delay_ms(unsigned int ms)
{
    unsigned int j;
    while (ms--)
        for (j = 0; j < 120; j++);
}

void main(void)
{
    TMOD = 0x01;        // T0 mode 1
    TH0 = TH_M1;
    TL0 = TL_M1;
    LED = 0xF0;         // 初值
    IT0 = 1;            // INT0 負緣觸發
    PX0 = 1;            // INT0 高優先權
    IE = 0x83;          // 全部設定好之後才開中斷：EA + ET0 + EX0
    TR0 = 1;            // 啟動 T0
    while (1);
}

// T0 中斷：每 5 次（約 0.25 秒）LED 反相
void timer0(void) interrupt 1
{
    TH0 = TH_M1;
    TL0 = TL_M1;
    if (++IntCount == 5)
    {
        IntCount = 0;
        LED = ~LED;
    }
}

// INT0 中斷：單燈從右跑到左一趟
void int0(void) interrupt 0
{
    unsigned char i;
    unsigned char saveLED = LED;   // 記住原本的 LED 狀態

    LED = 0xFE;                     // 1111 1110，最右邊亮
    for (i = 0; i < 7; i++)
    {
        delay_ms(250);              // 每步停 0.25 秒，才看得到
        LED = (LED << 1);    // 左移並補 1，保持只有一顆亮
    }
    delay_ms(250);

    Int0Count++;
    if (Int0Count >= 3)
    {
        TR0 = 0;                    // 停止 T0
        LED = 0xFF;                 // 全部熄滅
        while (1);                  // 停在這裡
    }

    LED = saveLED;                  // 還原 LED
    IE0 = 0;                        // 清除按鍵彈跳造成的重複觸發
}