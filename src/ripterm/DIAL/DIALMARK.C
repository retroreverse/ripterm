/* Dial marked. */

extern char PhoneEntry[];  /* Phone entry shared across routines */
extern int far CountMarked();
extern int far MarkedEntry();
extern int far ReadEntry();

/* Local call target for BCC. The object joiner resolves Dial in its own module. */
int far Dial() { }

/* Handle dial marked. Uses CountMarked and Dial. */
void far DialMarked(void)
{
    int value;  /* Result from MarkedEntry */
    int temp;

    temp = CountMarked();
    if (temp) {
        value = MarkedEntry(0);
        if (ReadEntry(value, PhoneEntry)) {
            Dial(PhoneEntry, value);
        }
    }
}
