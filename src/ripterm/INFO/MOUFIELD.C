/* Label the active mouse fields and report their count. */

#include <dos.h>

#pragma option -a-
typedef struct {
    int left, top, right, bottom;  /* Left, Top, Right, Bottom */
    char style[11];  /* Style */
    char far *text;  /* Text buffer */
    char state[49];  /* State */
} MouseField;
#pragma option -a.

extern MouseField far *Buttons;  /* Buttons shared across routines */
extern unsigned MessageBuf, MessageSeg;  /* Used together in CopyFile */
extern unsigned char ButtonCount;  /* Button count shared across routines */
extern char InfoFmtD[], InfoFmtDNone[], InfoFmtTotalMouseFieldsD[];  /* Used together in MouseFields */
extern void far bar(), rectangle(), setcolor(), setfillstyle();
extern void far setlinestyle(), settextstyle(), setwritemode();
extern int far sprintf(), textheight(), textwidth();
extern void far JustifyLeft(), ColorText(), ShowMouse(), HideMouse(),
    Message();

#define Label ((char far *)MK_FP(MessageSeg, MessageBuf))

/* Process field events for the mouse dialog. Uses HideMouse and ShowMouse. */
void far MouseFields(void)
{
    int i, x, y, width;  /* Result from textwidth */

    HideMouse();
    setwritemode(1);
    setcolor(7);
    setlinestyle(1, 0, 1);
    settextstyle(2, 0, 4);
    JustifyLeft();
    for (i = 0; ButtonCount > i; i++) {
        if (Buttons[i].left || Buttons[i].top ||
            Buttons[i].right || Buttons[i].bottom) {
            if (Buttons[i].text)
                sprintf(Label, InfoFmtD, i, Buttons[i].text);
            else
                sprintf(Label, InfoFmtDNone, i);
            setwritemode(0);
            width = textwidth(Label);
            x = Buttons[i].left + 5;
            y = Buttons[i].top + 3;
            setfillstyle(1, 11);
            bar(x, y, x + width + 5, textheight(Label) + y + 5);
            ColorText(0, Buttons[i].left + 3, Buttons[i].top + 3, Label);
            setcolor(7);
            setwritemode(1);
            rectangle(Buttons[i].left, Buttons[i].top,
                      Buttons[i].right, Buttons[i].bottom);
            setwritemode(0);
        }
    }
    setlinestyle(0, 0, 1);
    setwritemode(0);
    Message(-1, InfoFmtTotalMouseFieldsD, ButtonCount);
    ShowMouse();
}
