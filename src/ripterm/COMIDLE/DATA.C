/* Multitasker time slices. */

extern void far ComIdle();
char far *IdleHook = (char far *)ComIdle;   /* called while waiting */
