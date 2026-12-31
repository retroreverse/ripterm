/* Scroll the phone directory list down by one entry. */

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
extern char PhoneDownBuf[];  /* Working buffer used by PhoneDown */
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

/* Scroll the phone directory list down by one entry. Uses HideMouse and KeyClick. */
void far PhoneDown(int far *win)
{
    int i, left, top;  /* Left, Top */

    left = win[0];
    top = win[1];
    if (FirstEntry < 90) {
        HideMouse();
        for (i = 2; i <= 10; i++) {
            movmem(TermTxt250[i].label, TermTxt250[i - 1].label, 61);
            PhoneValue[i].down = TermTxt250[i].down;
            GetImage(left + TermTxt250[i].x,
                     top + TermTxt250[i].y,
                     left + TermTxt250[i].x + 485,
                     top + TermTxt250[i].y + 14,
                     MK_FP(WorkSeg, WorkBuf));
            putimage(left + PhoneValue[i].x, top + PhoneValue[i].y,
                     MK_FP(WorkSeg, WorkBuf), 0);
        }
        FirstEntry++;
        TermTxt250[10].down = PhoneDownBuf[FirstEntry];
        setmem(TermTxt250[10].label, 61, 0);
        if (ReadEntry(FirstEntry + 9, PhoneEntry))
            FormatEntry(9, PhoneEntry);
        ShowButton(win, 10, TermTxt250);
        ShowMouse();
    } else {
        KeyClick();
    }
}
