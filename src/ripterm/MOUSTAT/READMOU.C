/* Mouse driver coordinates. */

extern int MouseInstalled;
extern char MouseRegs[];
extern int MouseButtons;
extern int PointerX;
extern int PointerY;
extern int far int86();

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
