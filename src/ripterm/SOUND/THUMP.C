/* Thump. */

extern char QuietKeys;  /* Quiet keys shared across routines */
extern int far delay();
extern int far nosound();
extern int far sound();

/* Handle thump. Uses sound and nosound. */
void far Thump(void)
{
    if (!QuietKeys) {
        sound(50);
        delay(25);
        nosound();
        delay(10);
    }
}
