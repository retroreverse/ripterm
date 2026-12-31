/* Ring bell. */

extern char QuietKeys;  /* Quiet keys shared across routines */
extern int far delay();
extern int far nosound();
extern int far sound();

/* Handle ring bell. Uses sound and nosound. */
void far RingBell(void)
{
    int i;

    if (!QuietKeys) {
        i = 0;
        do {
            sound(320);
            delay(200);
            sound(160);
            delay(425);
            i++;
        } while (i < 3);
        nosound();
    }
}
