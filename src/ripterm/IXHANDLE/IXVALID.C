/* Index valid. */

extern long IxHandles;
extern int IxError;
extern int IxErrorSite;

int far IxValid(long index)
{
    char far *handle;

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
