/* Scroll the phone directory list up by one entry. */

#include <dos.h>

typedef struct {
    int x, y, flags;  /* Horizontal and vertical position */
    void far *normal, *pressed;  /* Normal, Pressed */
    int face, size;  /* Face, Storage size */
    char far *label;  /* Label */
    int limit;  /* Upper bound */
    char far *text;  /* Text buffer */
    unsigned char down;  /* Down */
    char rest[27];  /* Rest */
} PhoneBtn;

extern int FirstEntry;  /* First entry shared across routines */
extern char Marked[];  /* Marked shared across routines */
extern PhoneBtn PhoneValue[];  /* Shared by PhoneDown and PhoneUp */
extern PhoneBtn TermTxt250[];  /* Display text for EditEntries */
extern unsigned WorkBuf, WorkSeg;  /* Used together in ClearLink */
extern char PhoneEntry[];  /* Phone entry shared across routines */
extern void far KeyClick();
extern void far GetImage();
extern void far ShowMouse();
extern void far HideMouse();
extern void far movmem();
extern void far ShowButton();
extern int far ReadEntry();
extern void far putimage();
extern void far setmem(void far *, unsigned, char);

/* Local call target for BCC. The object joiner resolves FormatEntry in its own module. */
void far FormatEntry() {}

/* Scroll the phone directory list up by one entry. Uses HideMouse and KeyClick. */
void far PhoneUp(int far *win)
{
    int i, left, top;  /* Left, Top */

    left = win[0];
    top = win[1];
    if (FirstEntry != 0) {
        HideMouse();
        for (i = 10; i > 1; i--) {
            movmem(TermTxt250[i - 1].label, TermTxt250[i].label, 61);
            TermTxt250[i].down = PhoneValue[i].down;
            GetImage(left + PhoneValue[i].x,
                     top + PhoneValue[i].y,
                     left + PhoneValue[i].x + 485,
                     top + PhoneValue[i].y + 14,
                     MK_FP(WorkSeg, WorkBuf));
            putimage(left + TermTxt250[i].x, top + TermTxt250[i].y,
                     MK_FP(WorkSeg, WorkBuf), 0);
        }
        FirstEntry--;
        TermTxt250[1].down = Marked[FirstEntry];
        setmem(TermTxt250[1].label, 61, 0);
        if (ReadEntry(FirstEntry, PhoneEntry))
            FormatEntry(0, PhoneEntry);
        ShowButton(win, 1, TermTxt250);
        ShowMouse();
    } else {
        KeyClick();
    }
}
