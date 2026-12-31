/* Open window. */

extern int far ShowWindow();

/* Local call target for BCC. The object joiner resolves NewWindow in its own module. */
long far NewWindow() { }

/* Open window. Calls NewWindow and ShowWindow. */
long far OpenWindow(long start, long corner, long flags, int title)
{
    long window;  /* Result from NewWindow */

    if ((window = NewWindow(start, corner, flags, title))) {
        ShowWindow(window);
    }
    return window;
}
