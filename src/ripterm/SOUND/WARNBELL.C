/* Warning bell. */

extern char QuietKeys;  /* Quiet keys shared across routines */
extern int far delay();
extern int far nosound();
extern int far sound();

/* Handle warning bell. Uses sound and nosound. */
void far WarningBell(void)
{
    if (!QuietKeys) {
        sound(1000);
        delay(75);
        nosound();
        delay(75);
    }
}
