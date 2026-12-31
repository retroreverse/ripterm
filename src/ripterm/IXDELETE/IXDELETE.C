/* Index delete. */

extern int IxError;  /* Index error shared across routines */
extern int IxOperation;  /* Index operation shared across routines */
extern int IxErrorSite;  /* Index error site shared across routines */
extern int far IxRemove();
extern int far IxValidFile();
extern int far IxValid();

/* Delete index. Uses IxValid and IxRemove. */
int far IxDelete(char far *index, long page, int key, long slot)
{
    int result;  /* Result from IxRemove */
    char buf[16];  /* Working buffer */

    IxOperation = 15;
    if (!(IxValid(index)) || !(IxValidFile((*(long far *)(index + 4))))) {
        return -1;
    }
    (*(long *)buf) = page;
    (*(int *)(buf + 4)) = key;
    (*(long *)(buf + 6)) = slot;
    if ((*(long far *)((*(char far * far *)(index + 4)) + 2))) {
        result = IxRemove(index, buf);
    } else {
        IxError = 19;
        IxErrorSite = 25;
        result = -1;
    }
    return result;
}
