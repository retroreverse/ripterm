/* Keyboard input during transfers. */

extern void far XferKey();
char far *XferKeyHook = (char far *)XferKey;  /* Shared by AbortXfer and SetXferKey */
