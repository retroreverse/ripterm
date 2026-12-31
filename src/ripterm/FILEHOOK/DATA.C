/* Transfer file open hook. */

extern void far FileOpen();
char far *FileOpenHook = (char far *)FileOpen;  /* Shared by SetFileOpen and OpenXferFile */
