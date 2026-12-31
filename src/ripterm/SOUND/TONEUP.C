/* Tone up. */

extern char QuietKeys;
extern int far delay();
extern int far nosound();
extern int far sound();

void far ToneUp(void)
{
    int value;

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
