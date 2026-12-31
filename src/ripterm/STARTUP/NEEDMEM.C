/* Need memory. */

extern long MessageBuf;  /* Working buffer used by AboutPanel */
extern char StartupTxtInsufficientMemory[];  /* Display text for InitBuffers */
extern int far printf();
extern long far ClearAlloc();
extern int far Quit();

/* Handle need memory. Calls ClearAlloc and Quit. */
void far NeedMemory(void)
{
    if (!MessageBuf && !(MessageBuf = ClearAlloc(5504))) {
        printf(StartupTxtInsufficientMemory);
        Quit(99);
    }
}
