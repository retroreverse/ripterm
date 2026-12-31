/* Remove files. */

extern int far findfirst();
extern int far findnext();
extern int far unlink();

void far RemoveFiles(long data)
{
    int value;
    char buf[14];
    char buf2[30];

    value = findfirst(data, buf2, 0);
    while (!value) {
        unlink(buf);
        value = findnext(buf2);
    }
}
