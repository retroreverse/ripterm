/* Warning bell. */

extern char QuietKeys;
extern int far delay();
extern int far nosound();
extern int far sound();

void far WarningBell(void)
{
    if (!QuietKeys) {
        sound(1000);
        delay(75);
        nosound();
        delay(75);
    }
}
