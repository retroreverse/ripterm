/* Full path. */

extern int far strcpy();
extern int far PathDrive();
extern int far CurrentDrive();
extern int far PathParts();
extern int far CurrentDir();
extern int far PathDir();
extern int far PathFile();

long far FullPath(long path, long output, int size)
{
    int value;
    char far *cursor;
    char buf[4];
    char buf2[10];
    char buf3[6];
    char buf4[80];
    char buf5[66];

    cursor = (*(char far * *)&path);
    for (; (*(char far *)cursor) != 0; (*(int *)(char *)&cursor)++) {
        if ((*(char far *)cursor) == 47) {
            (*(char far *)cursor) = 92;
        }
    }
    cursor = (*(char far * *)&output);
    if ((PathDrive(path, buf4, 79)) == (-1)) {
        return 0L;
    }
    value = CurrentDrive(buf4, buf, 3);
    if (value == (-1) || (value + 1) > size) {
        return 0L;
    }
    strcpy(cursor, buf);
    (*(int *)(char *)&cursor) += value;
    size -= value;
    if ((PathParts(path, buf4, 79)) == (-1)) {
        return 0L;
    }
    value = CurrentDir(buf, buf4, buf5, 65);
    if (value == (-1) || (value + 1) > size) {
        return 0L;
    }
    strcpy(cursor, buf5);
    (*(int *)(char *)&cursor) += value;
    size -= value;
    value = PathDir(path, buf2, 9);
    if (value == (-1) || (value + 1) > size) {
        return 0L;
    }
    strcpy(cursor, buf2);
    (*(int *)(char *)&cursor) += value;
    size -= value;
    value = PathFile(path, buf3, 5);
    if (value == (-1) || (value + 1) > size) {
        return 0L;
    }
    strcpy(cursor, buf3);
    return output;
}
