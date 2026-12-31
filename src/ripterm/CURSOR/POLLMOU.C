/* Poll mouse. */

extern int MouseDelay;  /* Mouse delay shared across routines */
extern int MouseVisible;  /* Mouse visible shared across routines */
extern int far ShowMouse();

/* Poll mouse. Calls ShowMouse. */
void far PollMouse(void)
{
    if (!MouseVisible && (++MouseDelay) == 2500) {
        ShowMouse();
        MouseDelay = 0;
    }
}
