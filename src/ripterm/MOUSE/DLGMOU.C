/* Dialog mouse setup. */

extern int MouseInstalled;
extern int far InitMouse();

int far DialogMouse(void)
{
    if (MouseInstalled) {
        return InitMouse();
    }
    return 0;
}
