/* Term bell. */

extern char QuietBell;
extern int far delay();
extern int far nosound();
extern int far sound();

void far TermBell(void)
{
    if (!QuietBell) {
        sound(1000);
        delay(75);
        nosound();
        delay(75);
    }
}
