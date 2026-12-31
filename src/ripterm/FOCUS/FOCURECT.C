/* Focus rect. */

extern char far *Buttons;
extern char FocusShown;
extern int far rectangle();
extern int far setcolor();

void far FocusRect(void)
{
    char far *ptr;

    setcolor(5);
    ptr = Buttons + (FocusShown * 72);
    rectangle((*(int far *)ptr) - 1, (*(int far *)(ptr + 2)) - 1, (*(int far
        *)(ptr + 4)) + 1, (*(int far *)(ptr + 6)) + 1);
}
