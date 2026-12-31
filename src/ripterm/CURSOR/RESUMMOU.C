/* Resume mouse. */

extern int MouseX;  /* Shared by ResumeMouse and SuspendMouse */
extern int MouseY;  /* Shared by ResumeMouse and SuspendMouse */
extern int ResumeMouseValue;  /* Referenced by ResumeMouse */
extern int MouseVisible;  /* Mouse visible shared across routines */
extern int far GetMouse();
extern int far ShowMouse();

/* Resume mouse. Calls GetMouse and ShowMouse. */
void far ResumeMouse(void)
{
    int x;
    int y;

    if (!MouseVisible) {
        if (!ResumeMouseValue) {
            GetMouse((char far *)&x, (char far *)&y);
            if (x != MouseX || y != MouseY) {
                ShowMouse();
            }
        }
        ResumeMouseValue++;
        if (ResumeMouseValue == 4) {
            ResumeMouseValue = 0;
        }
    }
}
