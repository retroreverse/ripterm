/* Close an index and release its file on the last close. */

extern int IxError;
extern int IxOperation;
extern int IxErrorSite;
extern int far IxFlush();
extern int far IxFreeFile();
extern int far IxValidFile();
extern int far IxFreeHandle();
extern int far IxValid();
extern int far CacheClose();

int far IxClose(char far *handle)
{
    int error, site;
    char far *file;

    IxOperation = 3;
    IxError = (error = 0);
    IxErrorSite = (site = 0);
    file = (*(char far **)(handle + 4));
    if (IxValid(handle) && IxValidFile(file)) {
        if ((IxFlush(handle)) == -1) {
            IxOperation = 3;
        } else {
            IxOperation = 3;
            if ((IxFreeHandle(handle)) == -1) {
                error = IxError;
                site = IxErrorSite;
            }
            if ((--(*(int far *)(file + 30))) <= 0) {
                if ((CacheClose((*(long far *)(file + 32)))) != 1 && !error) {
                    error = 11;
                    site = 18;
                }
                if ((IxFreeFile(file)) == -1 && !error) {
                    error = IxError;
                    site = IxErrorSite;
                }
            }
            if (!(IxError = error)) {
                return 1;
            }
            IxErrorSite = site;
        }
    }
    return -1;
}
