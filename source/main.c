#define ARM9 1
#define __NDS__ 1

// Отключаем новую библиотеку calico и просим использовать старую
#define NDS_USE_LEGACY_GRAPHICS 1

#include <nds.h>
#include <stdio.h>

int main(void) {
    // Инициализация старого 2D движка
    videoSetMode(MODE_0_2D); 
    vramSetBankA(VRAM_A_MAIN_BG);
    
    // Консоль на верхнем экране
    consoleInit(0, 0, BgType_Text4bpp, BgSize_T_256x256, 0, 2, true, true);
    
    touchPosition touch;
    int score = 0;
    char scoreText[32];

    while (1) {
        scanKeys();
        touchRead(&touch);

        consoleClear();
        sprintf(scoreText, "Score: %d\n\n", score);
        iprintf(scoreText);
        iprintf("Touch the bottom screen\nto score a point!\n");

        if (keysDown() & KEY_TOUCH) {
            if (touch.px > 64 && touch.px < 192 && touch.py > 64 && touch.py < 128) {
                score++;
            }
        }

        swiWaitForVBlank();
    }
    return 0;
}
