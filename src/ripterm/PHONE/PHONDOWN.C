/* Scroll the phone directory list down by one entry. */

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
extern char PhoneDownBuf[];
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

void far PhoneDown(int far *win)
{
    int i, left, top;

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
