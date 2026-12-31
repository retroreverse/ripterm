/* Tone up. */

extern char QuietKeys;  /* Quiet keys shared across routines */
extern int far delay();
extern int far nosound();
extern int far sound();

/* Handle tone up. Uses sound and nosound. */
void far ToneUp(void)
{
    int value;  /* Passed to sound */

    if (!QuietKeys) {
        value = 50;
        while (value <= 2500) {
            sound(value);
            delay(2);
            value += 20;
        }
        nosound();
    }
}
