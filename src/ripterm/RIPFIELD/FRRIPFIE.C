/* Free RIP fields. */

extern char far *Buttons;
extern unsigned char ButtonCount;
extern char ButtonText[];
extern int far setmem(char far *, int, char);
extern int far FreeBlock();

void far FreeRipFields(void)
{
    int i;

    i = 0;
    do {
        FreeBlock(&ButtonText[i << 2]);
        i++;
    } while (i < 36);
    setmem(ButtonText, 144, (char)0);
    i = 0;
    do {
        FreeBlock(Buttons + (i * 72) + 19);
        FreeBlock(Buttons + (i * 72) + 23);
        FreeBlock(Buttons + (i * 72) + 51);
        FreeBlock(Buttons + (i * 72) + 59);
        setmem(Buttons + (i * 72), 72, (char)0);
        i++;
    } while (i < 128);
    ButtonCount = 0;
}
