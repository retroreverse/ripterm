/* Index find file. */

extern long IxFiles;
extern int far strcmp();

long far IxFindFile(long index)
{
    char far *file;

    file = (*(char far * *)&IxFiles);
    while (file) {
        if (!(strcmp(index, file + 36))) {
            return file;
        }
        file = (*(char far * far *)(file + 26));
    }
    return 0L;
}
