/* Write field. */

extern int far strlen();
extern int far write();

/* Write field. Calls strlen and write. */
int far WriteField(int dest, long src)
{
    int length;  /* Data length */

    if (src) {
        length = (strlen(src)) + 1;
        if ((write(dest, (char far *)&length, 2)) != 2) {
            return 0;
        }
        if ((write(dest, src, length)) != length) {
            return 0;
        }
    }
    return 1;
}
