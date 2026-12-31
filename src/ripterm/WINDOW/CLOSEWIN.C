/* Close window. */

/* Local call target for BCC. The object joiner resolves FreeWindow in its own module. */
int far FreeWindow() { }
/* Local call target for BCC. The object joiner resolves HideWindow in its own module. */
int far HideWindow() { }

/* Close window. Calls HideWindow and FreeWindow. */
long far CloseWindow(long window)
{
    HideWindow(window);
    FreeWindow(window);
    return 0L;
}
