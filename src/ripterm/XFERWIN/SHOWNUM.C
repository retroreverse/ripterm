/* Show the average transfer speed. */

#include <dos.h>

typedef struct {
    int x, y, width, height;
} Window;

extern unsigned XferWindow, XferArea;
extern unsigned XferwinValue;
extern int XferwinValue2;
extern char XferwinFmtLd[];
extern void far outtextxy();
extern char far *Format();

#define FRAME (*(Window far **)&XferWindow)
#define WIN ((Window far *)MK_FP(XferArea, XferWindow))

int far ClearField() {}
int far FieldInk() {}

void far ShowNumber(int hours, int minutes, int seconds, long count)
{
    long elapsed;

    FieldInk();
    ClearField(WIN->x + 158, WIN->y + 115, FRAME->x + FRAME->width - 20,
               FRAME->y + 124);
    if ((elapsed = 3600L * hours + 60L * minutes + seconds) > 0) {
        _AX = (int)(count / elapsed);
        XferwinValue2 = _DX;
        XferwinValue = _AX;
        outtextxy(FRAME->x + 158, FRAME->y + 116,
                  Format(XferwinFmtLd, _AX, _DX));
    }
}
