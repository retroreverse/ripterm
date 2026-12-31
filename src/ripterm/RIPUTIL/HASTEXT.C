/* Has text. */

/* Test for text. Called by RipCommand and WrapText. */
int far HasText(char far *text)
{
    if (text && (*(char far *)text) != 0) {
        return 1;
    }
    return 0;
}
