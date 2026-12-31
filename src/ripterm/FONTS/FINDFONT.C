/* Find font. */

extern char far *FontData;
extern int FontCount;
extern int StartupValue;

void far FindFont(void)
{
    int i, j;

    i = 0;
    j = 0;
    for (; j < FontCount; j++) {
        if (((long)(unsigned)i) < (*(long far *)(FontData + (j * 42) + 34))) {
            i = (*(int far *)(FontData + (j * 42) + 34));
        }
    }
    StartupValue = i * 255;
}
