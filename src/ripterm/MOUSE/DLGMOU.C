/* Dialog mouse setup. */

extern int MouseInstalled;  /* Mouse installed shared across routines */
extern int far InitMouse();

/* Determine the dialog mouse. Calls InitMouse. */
int far DialogMouse(void)
{
    if (MouseInstalled) {
        return InitMouse();
    }
    return 0;
}
