/* Index valid file. */

extern long IxFiles;
extern int IxError;
extern int IxErrorSite;

int far IxValidFile(long index)
{
    char far *file;

    file = (*(char far * *)&IxFiles);
    while (file) {
        if ((*(long *)&file) == index) {
            return 1;
        }
        file = (*(char far * far *)(file + 26));
    }
    IxError = 14;
    IxErrorSite = 10;
    return 0;
}
