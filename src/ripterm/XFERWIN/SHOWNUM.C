/* Show the average transfer speed. */

#include <dos.h>

typedef struct {
    int x, y, width, height;  /* Origin and dimensions */
} Window;

extern unsigned XferWindow, XferArea;  /* Group of 2 shared values */
extern unsigned XferwinValue;  /* Shared by ShowNumber and ShowTime */
extern int XferwinValue2;  /* Shared by ShowNumber and ShowTime */
extern char XferwinFmtLd[];  /* Format template for ShowNumber */
extern void far outtextxy();
extern char far *Format();

#define FRAME (*(Window far **)&XferWindow)
#define WIN ((Window far *)MK_FP(XferArea, XferWindow))

/* Local call target for BCC. The object joiner resolves ClearField in its own module. */
int far ClearField() {}
/* Local call target for BCC. The object joiner resolves FieldInk in its own module. */
int far FieldInk() {}

/* Show the average transfer speed. Uses FieldInk and Format. */
void far ShowNumber(int hours, int minutes, int seconds, long count)
{
    long elapsed;  /* Elapsed */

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
