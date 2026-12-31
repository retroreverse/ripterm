/* Chirp. */

extern char QuietKeys;  /* Quiet keys shared across routines */
extern int far delay();
extern int far nosound();
extern int far sound();

/* Handle chirp. Uses sound and nosound. */
void far Chirp(void)
{
    if (!QuietKeys) {
        sound(1125);
        delay(17);
        nosound();
        sound(775);
        delay(14);
        nosound();
        sound(625);
        delay(10);
        nosound();
        sound(725);
        delay(14);
        nosound();
        sound(825);
        delay(10);
        nosound();
        sound(600);
        delay(25);
        nosound();
        delay(45);
    }
}
