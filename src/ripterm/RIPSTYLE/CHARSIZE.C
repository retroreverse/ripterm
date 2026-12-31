/* Set the character size from a single digit. */

extern int CharSize;  /* Character size shared across routines */
extern int far DrawStatus();

/* Set the character size from a single digit. Calls DrawStatus. */
void far SetCharSize(int digit)
{
    CharSize = digit - 48;
    if (!CharSize) {
        CharSize = 10;  /* zero stands for ten */
    }
    DrawStatus();
}
