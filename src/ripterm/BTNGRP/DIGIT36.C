/* Digit 36. */

int far Digit36(char ch)
{
    if (ch >= 48 && ch <= 57) {
        return ((char)ch) - 48;
    }
    if (ch >= 65 && ch <= 90) {
        return ((char)ch) - 55;
    }
    return 0;
}
