/* Invert group. */

extern char far *Buttons;
extern unsigned char ButtonCount;
extern int far setcolor();
extern int far setlinestyle();
extern int far setwritemode();
extern int far ApplyPen();

int far GroupButton() { }
int far MarkButton() { }

void far InvertGroup(int group)
{
    int i;

    if (group <= 36 && GroupButton(group)) {
        setwritemode(1);
        setcolor(14);
        setlinestyle(1, 0, 1);
        i = 0;
        for (; ButtonCount > i; i++) {
            if ((*(int far *)(Buttons + (i * 72) + 55))) {
                MarkButton(Buttons + (i * 72), 0);
            }
        }
        ApplyPen();
    }
}
