/* Focus rect. */

extern char far *Buttons;  /* Buttons shared across routines */
extern char FocusShown;  /* Focus shown shared across routines */
extern int far rectangle();
extern int far setcolor();

/* Handle focus rectangle. Calls setcolor and rectangle. */
void far FocusRect(void)
{
    char far *ptr;

    setcolor(5);
    ptr = Buttons + (FocusShown * 72);
    rectangle((*(int far *)ptr) - 1, (*(int far *)(ptr + 2)) - 1, (*(int far
        *)(ptr + 4)) + 1, (*(int far *)(ptr + 6)) + 1);
}
