/* Dial marked. */

extern char PhoneEntry[];
extern int far CountMarked();
extern int far MarkedEntry();
extern int far ReadEntry();

int far Dial() { }

void far DialMarked(void)
{
    int value;
    int temp;

    temp = CountMarked();
    if (temp) {
        value = MarkedEntry(0);
        if (ReadEntry(value, PhoneEntry)) {
            Dial(PhoneEntry, value);
        }
    }
}
