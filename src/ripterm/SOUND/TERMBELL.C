/* Term bell. */

extern char QuietBell;  /* Quiet bell shared across routines */
extern int far delay();
extern int far nosound();
extern int far sound();

/* Handle term bell. Uses sound and nosound. */
void far TermBell(void)
{
    if (!QuietBell) {
        sound(1000);
        delay(75);
        nosound();
        delay(75);
    }
}
