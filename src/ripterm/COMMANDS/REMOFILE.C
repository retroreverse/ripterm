/* Remove files. */

extern int far findfirst();
extern int far findnext();
extern int far unlink();

/* Remove files. Uses findfirst and findnext. */
void far RemoveFiles(long data)
{
    int value;  /* Result from findfirst */
    char buf[14];  /* Passed to unlink */
    char buf2[30];  /* Passed to findnext */

    value = findfirst(data, buf2, 0);
    while (!value) {
        unlink(buf);
        value = findnext(buf2);
    }
}
