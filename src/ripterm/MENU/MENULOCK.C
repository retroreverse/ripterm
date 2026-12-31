/* Menu locks. */

extern char far *Setup;
extern int far bioskey();

void far MenuLocks(void)
{
    if ((bioskey(2)) & 16) {
        (*(int far *)(Setup + 20)) = 1;
    } else {
        (*(int far *)(Setup + 20)) = 0;
    }
}
