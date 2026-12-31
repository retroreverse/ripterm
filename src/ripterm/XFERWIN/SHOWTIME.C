/* Display the time left at the current transfer speed. */

#include <dos.h>

typedef struct {
    int x, y, width, height;  /* Origin and dimensions */
} Window;

extern unsigned XferWindow, XferArea;  /* Group of 2 shared values */
extern unsigned XferwinValue, FilePos, FileSize;  /* Used together in ShowTime */
extern int XferwinValue2, FilePosHi, FileSizeHi;  /* Used together in ShowTime */
extern char XferwinFmt02D22D[], XferwinFmt02D02D22D[];  /* Used together in ShowRate */
extern void far outtextxy();
extern char far *Format();

#define PAIR(hi, lo) ((long)MK_FP(hi, lo))
#define FRAME (*(Window far **)&XferWindow)
#define WIN ((Window far *)MK_FP(XferArea, XferWindow))

/* Local call target for BCC. The object joiner resolves ClearField in its own module. */
int far ClearField() {}
/* Local call target for BCC. The object joiner resolves FieldInk in its own module. */
int far FieldInk() {}

/* Display the time left at the current transfer speed. Uses FieldInk and Format. */
void far ShowTime(void)
{
    int hours, minutes, seconds;  /* Hours, Minutes, Seconds */
    long elapsed;  /* Elapsed */

    FieldInk();
    ClearField(WIN->x + 158, WIN->y + 102, FRAME->x + FRAME->width - 20,
               FRAME->y + 111);
    if (PAIR(XferwinValue2, XferwinValue) > 0) {
        elapsed = (PAIR(FileSizeHi, FileSize) - PAIR(FilePosHi, FilePos)) /
                  PAIR(XferwinValue2, XferwinValue);
        hours = elapsed / 3600L;
        elapsed -= 3600L * hours;
        minutes = elapsed / 60L;
        elapsed -= 60L * minutes;
        seconds = elapsed % 60L;
        outtextxy(FRAME->x + 158, FRAME->y + 103,
                  !hours
                      ? Format(XferwinFmt02D22D, minutes, seconds)
                      : Format(XferwinFmt02D02D22D, hours, minutes, seconds));
    }
}
