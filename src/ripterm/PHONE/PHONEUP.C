/* Scroll the phone directory list up by one entry. */

#include <dos.h>

typedef struct {
    int x, y, flags;
    void far *normal, *pressed;
    int face, size;
    char far *label;
    int limit;
    char far *text;
    unsigned char down;
    char rest[27];
} PhoneBtn;

extern int FirstEntry;
extern char Marked[];
extern PhoneBtn PhoneValue[];
extern PhoneBtn TermTxt250[];
extern unsigned WorkBuf, WorkSeg;
extern char PhoneEntry[];
extern void far KeyClick();
extern void far GetImage();
extern void far ShowMouse();
extern void far HideMouse();
extern void far movmem();
extern void far ShowButton();
extern int far ReadEntry();
extern void far putimage();
extern void far setmem(void far *, unsigned, char);

void far FormatEntry() {}

void far PhoneUp(int far *win)
{
    int i, left, top;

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
