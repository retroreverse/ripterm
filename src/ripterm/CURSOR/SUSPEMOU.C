/* Suspend mouse. */

extern char MouseX[];  /* Shared by ResumeMouse and SuspendMouse */
extern char MouseY[];  /* Shared by ResumeMouse and SuspendMouse */
extern int MouseVisible;  /* Mouse visible shared across routines */
extern int far GetMouse();
extern int far HideMouse();

/* Suspend mouse. Calls GetMouse and HideMouse. */
void far SuspendMouse(void)
{
    if (MouseVisible) {
        GetMouse(MouseX, MouseY);
        HideMouse();
    }
}
