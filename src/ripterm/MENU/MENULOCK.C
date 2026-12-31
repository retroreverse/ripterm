/* Menu locks. */

extern char far *Setup;  /* Setup shared across routines */
extern int far bioskey();

/* Handle menu locks. Calls bioskey. */
void far MenuLocks(void)
{
    if ((bioskey(2)) & 16) {
        (*(int far *)(Setup + 20)) = 1;
    } else {
        (*(int far *)(Setup + 20)) = 0;
    }
}
