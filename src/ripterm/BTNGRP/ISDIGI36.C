/* Is digit 36. */

/* Test whether the character is a valid base-36 digit. */
int far IsDigit36(char ch)
{
    if (ch >= 48 && ch <= 57) {
        return 1;
    }
    if (ch >= 65 && ch <= 90) {
        return 1;
    }
    return 0;
}
