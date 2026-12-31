/* Keyboard input during transfers. */

extern void far XferKey();
char far *XferKeyHook = (char far *)XferKey;
