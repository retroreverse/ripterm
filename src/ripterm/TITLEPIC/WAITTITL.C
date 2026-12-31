/* Wait for a keystroke or mouse click on the title screen. */

#include <bios.h>
#include <mem.h>

extern int RipPalette[], SavedPalette[], TitleShown;  /* Used together in WaitTitle */
extern void far clearviewport(), ShowMouse(), setcolor();
extern void far setfillstyle(), setpalette();
extern int far LeftButton();

/* Wait for a keystroke or mouse click on the title screen. Called by InitTerminal. */
void far WaitTitle(void)
{
    int i;

    if (!TitleShown)
        return;
    setcolor(0);
    for (;;) {
        if (bioskey(1)) {
            bioskey(0);
            break;
        }
        if (LeftButton()) {
            while (LeftButton())
                ;
            break;
        }
    }
    setcolor(15);
    setfillstyle(1, 15);
    setpalette(0, SavedPalette[i] = 0);
    clearviewport();
    for (i = 1; i < 16; i++)
        setpalette(i, RipPalette[i]);
    movmem(RipPalette, SavedPalette, 32);
    ShowMouse();
}
