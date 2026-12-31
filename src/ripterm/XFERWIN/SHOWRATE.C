/* Update the transfer speed and elapsed time. */

#include <dos.h>

typedef struct {
    int x, y, width, height;  /* Origin and dimensions */
} Window;

extern unsigned XferWindow, XferArea;  /* Group of 2 shared values */
extern unsigned FilePos, FileSize, StartTime, LastTime;  /* Used together in ShowRate */
extern int FilePosHi, FileSizeHi, StartTimeHi, LastTimeHi;  /* Used together in ShowRate */
extern char XferwinFmt02D22D[], XferwinFmt02D02D22D[];  /* Used together in ShowRate */
extern char far *Format();

#define PAIR(hi, lo) ((long)MK_FP(hi, lo))
#define FRAME (*(Window far **)&XferWindow)
#define WIN ((Window far *)MK_FP(XferArea, XferWindow))

/* Local call target for BCC. The object joiner resolves FieldText in its own module. */
int far FieldText() {}
/* Local call target for BCC. The object joiner resolves ShowTime in its own module. */
int far ShowTime() {}
/* Local call target for BCC. The object joiner resolves ShowNumber in its own module. */
int far ShowNumber() {}

/* Update the transfer speed and elapsed time. Uses ShowNumber and FieldText. */
void far ShowRate(void)
{
    int hours, minutes, seconds;  /* Passed to ShowNumber, Minutes, Seconds */
    long elapsed;  /* Result from PAIR */
    char far *volatile text;  /* Text buffer */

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
