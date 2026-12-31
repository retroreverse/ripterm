/* Index valid file. */

extern long IxFiles;  /* Index files shared across routines */
extern int IxError;  /* Index error shared across routines */
extern int IxErrorSite;  /* Index error site shared across routines */

/* Handle valid file in the index tree. */
int far IxValidFile(long index)
{
    char far *file;  /* File reference */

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
