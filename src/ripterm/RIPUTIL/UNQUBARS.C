/* Mark quoted bars before splitting the command. */

/* Mark quoted bars before splitting the command. Called by RipCommand. */
long far UnquoteBars(long text)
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
            if ((*(char far *)src) == 124) {
                (*(char far *)dest) = -1;  /* protect the bar until dispatch */
                dest++;
                src++;
                continue;
            }
        }
        (*(char far *)dest) = (*(char far *)src);
        src++;
        dest++;
    }
    (*(char far *)dest) = 0;
    return text;
}
