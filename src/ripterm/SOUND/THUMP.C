/* Thump. */

extern char QuietKeys;
extern int far delay();
extern int far nosound();
extern int far sound();

void far Thump(void)
{
    if (!QuietKeys) {
        sound(50);
        delay(25);
        nosound();
        delay(10);
    }
}
