/* Tone down. */

extern char QuietKeys;
extern int far delay();
extern int far nosound();
extern int far sound();

void far ToneDown(void)
{
    int value;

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
