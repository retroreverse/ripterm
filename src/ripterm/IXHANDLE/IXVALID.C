/* Index valid. */

extern long IxHandles;  /* Index handles shared across routines */
extern int IxError;  /* Index error shared across routines */
extern int IxErrorSite;  /* Index error site shared across routines */

/* Handle valid in the index tree. */
int far IxValid(long index)
{
    char far *handle;  /* Resource handle */

    handle = (*(char far * *)&IxHandles);
    while (handle) {
        if ((*(long *)&handle) == index) {
            return 1;
        }
        handle = (*(char far * far *)handle);
    }
    IxError = 15;
    IxErrorSite = 10;
    return 0;
}
