/* Free window. */

extern int far farfree();
extern int far FreePanes();

/* Free window. Calls FreePanes. */
void far FreeWindow(char far *window)
{
    if (!((*(int far *)(window + 60)) & 2)) {
        FreePanes(window);
    }
    if (window) {
        farfree(window);
    }
}
