/* Full path. */

extern int far strcpy();
extern int far PathDrive();
extern int far CurrentDrive();
extern int far PathParts();
extern int far CurrentDir();
extern int far PathDir();
extern int far PathFile();

/* Determine the full path. Uses PathDrive and PathFile. */
long far FullPath(long path, long output, int size)
{
    int value;  /* Result from CurrentDrive */
    char far *cursor;  /* Passed to strcpy */
    char buf[4];  /* Passed to CurrentDir */
    char buf2[10];  /* Buffer 2 */
    char buf3[6];  /* Buffer 3 */
    char buf4[80];  /* Passed to CurrentDrive */
    char buf5[66];  /* Buffer 5 */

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
