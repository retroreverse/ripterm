/* Set file open. */

extern long FileOpenHook;

void far SetFileOpen(long handler)
{
    FileOpenHook = handler;
}
