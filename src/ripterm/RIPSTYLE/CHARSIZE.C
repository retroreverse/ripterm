/* Set the character size from a single digit. */

extern int CharSize;
extern int far DrawStatus();

void far SetCharSize(int digit)
{
    CharSize = digit - 48;
    if (!CharSize) {
        CharSize = 10;  /* zero stands for ten */
    }
    DrawStatus();
}
