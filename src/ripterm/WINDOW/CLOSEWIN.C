/* Close window. */

int far FreeWindow() { }
int far HideWindow() { }

long far CloseWindow(long window)
{
    HideWindow(window);
    FreeWindow(window);
    return 0L;
}
