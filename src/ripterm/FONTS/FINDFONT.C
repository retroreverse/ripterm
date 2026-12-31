/* Find font. */

extern char far *FontData;  /* Font data shared across routines */
extern int FontCount;  /* Shared by FindFont and OpenFonts */
extern int StartupValue;  /* Shared by FindFont and InitTerminal */

/* Find font. Called by InitTerminal. */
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
