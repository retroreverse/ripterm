/* Set file open. */

extern long FileOpenHook;  /* Shared by SetFileOpen and OpenXferFile */

/* Set file open hook to handler. */
void far SetFileOpen(long handler)
{
    FileOpenHook = handler;
}
