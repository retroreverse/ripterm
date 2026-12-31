/* Transfer cancellation. */

extern void far CheckCancel();
char far *CancelHook = (char far *)CheckCancel;
