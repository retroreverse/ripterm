/* Index delete. */

extern int IxError;
extern int IxOperation;
extern int IxErrorSite;
extern int far IxRemove();
extern int far IxValidFile();
extern int far IxValid();

int far IxDelete(char far *index, long page, int key, long slot)
{
    int result;
    char buf[16];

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
