/* Key click. */

extern char QuietKeys;  /* Quiet keys shared across routines */
extern int far delay();
extern int far nosound();
extern int far sound();

/* Handle key click. Uses sound and nosound. */
void far KeyClick(void)
{
    if (!QuietKeys) {
        sound(1000);
        delay(25);
        nosound();
    }
}
