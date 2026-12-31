/* Suspend mouse. */

extern char MouseX[];
extern char MouseY[];
extern int MouseVisible;
extern int far GetMouse();
extern int far HideMouse();

void far SuspendMouse(void)
{
    if (MouseVisible) {
        GetMouse(MouseX, MouseY);
        HideMouse();
    }
}
