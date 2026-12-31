/* Remove the backslash from quoted characters. */

/* Remove the backslash from quoted characters. */
long far Unquote(long text)
{
    char far *dest;  /* Destination address */
    char far *src;  /* Source address */

    dest = (src = (*(char far * *)&text));
    while ((*(char far *)src) != 0) {
        if ((*(char far *)src) == 92) {
            src++;
            if ((*(char far *)dest) == 0) {
                break;
            }
        }
        (*(char far *)dest) = (*(char far *)src);
        src++;
        dest++;
    }
    (*(char far *)dest) = 0;
    return text;
}
