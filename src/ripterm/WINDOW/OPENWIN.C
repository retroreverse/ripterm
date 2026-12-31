/* Open window. */

extern int far ShowWindow();

long far NewWindow() { }

long far OpenWindow(long start, long corner, long flags, int title)
{
    long window;

    if ((window = NewWindow(start, corner, flags, title))) {
        ShowWindow(window);
    }
    return window;
}
