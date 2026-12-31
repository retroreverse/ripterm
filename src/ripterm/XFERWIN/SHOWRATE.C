/* Update the transfer speed and elapsed time. */

#include <dos.h>

typedef struct {
    int x, y, width, height;
} Window;

extern unsigned XferWindow, XferArea;
extern unsigned FilePos, FileSize, StartTime, LastTime;
extern int FilePosHi, FileSizeHi, StartTimeHi, LastTimeHi;
extern char XferwinFmt02D22D[], XferwinFmt02D02D22D[];
extern char far *Format();

#define PAIR(hi, lo) ((long)MK_FP(hi, lo))
#define FRAME (*(Window far **)&XferWindow)
#define WIN ((Window far *)MK_FP(XferArea, XferWindow))

int far FieldText() {}
int far ShowTime() {}
int far ShowNumber() {}

void far ShowRate(void)
{
    int hours, minutes, seconds;
    long elapsed;
    char far *volatile text;

    elapsed = PAIR(LastTimeHi, LastTime) - PAIR(StartTimeHi, StartTime);
    hours = elapsed / 3600L;
    elapsed -= 3600L * hours;
    minutes = elapsed / 60L;
    elapsed -= 60L * minutes;
    seconds = elapsed % 60L;
    ShowNumber(hours, minutes, seconds, FilePos, FilePosHi);
    if (PAIR(FileSizeHi, FileSize) > 0)
        ShowTime();
    text = !hours ? Format(XferwinFmt02D22D, minutes, seconds)
                  : Format(XferwinFmt02D02D22D, hours, minutes, seconds);
    FieldText(WIN->x + 158, WIN->y + 90, FRAME->x + FRAME->width - 20,
              FRAME->y + 98, text);
}
