/* Invert group. */

extern char far *Buttons;  /* Buttons shared across routines */
extern unsigned char ButtonCount;  /* Button count shared across routines */
extern int far setcolor();
extern int far setlinestyle();
extern int far setwritemode();
extern int far ApplyPen();

/* Local call target for BCC. The object joiner resolves GroupButton in its own module. */
int far GroupButton() { }
/* Local call target for BCC. The object joiner resolves MarkButton in its own module. */
int far MarkButton() { }

/* Invert group. Uses GroupButton and ApplyPen. */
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
