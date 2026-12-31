/* Trill. */

extern char QuietKeys;  /* Quiet keys shared across routines */
extern int far delay();
extern int far nosound();
extern int far sound();

/* Handle trill. Uses sound and nosound. */
void far Trill(void)
{
    int i;

    if (!QuietKeys) {
        i = 0;
        do {
            sound(1300);
            delay(10);
            sound(1200);
            delay(10);
            sound(1100);
            delay(10);
            sound(1000);
            delay(10);
            sound(900);
            delay(10);
            sound(800);
            delay(10);
            sound(700);
            delay(10);
            sound(850);
            delay(10);
            sound(950);
            delay(10);
            i++;
        } while (i < 4);
        nosound();
    }
}
