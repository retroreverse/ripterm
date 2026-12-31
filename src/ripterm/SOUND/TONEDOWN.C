/* Tone down. */

extern char QuietKeys;  /* Quiet keys shared across routines */
extern int far delay();
extern int far nosound();
extern int far sound();

/* Handle tone down. Uses sound and nosound. */
void far ToneDown(void)
{
    int value;  /* Passed to sound */

    if (!QuietKeys) {
        value = 2500;
        while (value >= 50) {
            sound(value);
            delay(2);
            value -= 20;
        }
        nosound();
    }
}
