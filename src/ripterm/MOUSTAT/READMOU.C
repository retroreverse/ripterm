/* Mouse driver coordinates. */

extern int MouseInstalled;  /* Mouse installed shared across routines */
extern char MouseRegs[];  /* Referenced by ReadMouse */
extern int MouseButtons;  /* Referenced by ReadMouse */
extern int PointerX;  /* Referenced by ReadMouse */
extern int PointerY;  /* Referenced by ReadMouse */
extern int far int86();

/* Read mouse. Calls int86. */
int far ReadMouse(char far *x, char far *y)
{
    if (MouseInstalled) {
        (*(int *)MouseRegs) = 3;
        int86(51, MouseRegs, MouseRegs);
        (*(int far *)x) = PointerX;
        (*(int far *)y) = PointerY;
        return MouseButtons;
    } else {
        (*(int far *)x) = 0;
        (*(int far *)y) = 0;
        return 0;
    }
}
