/* Ring bell. */

extern char QuietKeys;
extern int far delay();
extern int far nosound();
extern int far sound();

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
