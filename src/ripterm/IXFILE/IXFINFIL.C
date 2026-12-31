/* Index find file. */

extern long IxFiles;  /* Index files shared across routines */
extern int far strcmp();

/* Find index file. Calls strcmp. */
long far IxFindFile(long index)
{
    char far *file;  /* Value returned to the caller */

    file = (*(char far * *)&IxFiles);
    while (file) {
        if (!(strcmp(index, file + 36))) {
            return file;
        }
        file = (*(char far * far *)(file + 26));
    }
    return 0L;
}
