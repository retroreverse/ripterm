/* Poll mouse. */

extern int MouseDelay;
extern int MouseVisible;
extern int far ShowMouse();

void far PollMouse(void)
{
    if (!MouseVisible && (++MouseDelay) == 2500) {
        ShowMouse();
        MouseDelay = 0;
    }
}
