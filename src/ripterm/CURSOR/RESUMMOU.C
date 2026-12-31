/* Resume mouse. */

extern int MouseX;
extern int MouseY;
extern int ResumeMouseValue;
extern int MouseVisible;
extern int far GetMouse();
extern int far ShowMouse();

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
