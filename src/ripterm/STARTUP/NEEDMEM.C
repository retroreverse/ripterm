/* Need memory. */

extern long MessageBuf;
extern char StartupTxtInsufficientMemory[];
extern int far printf();
extern long far ClearAlloc();
extern int far Quit();

void far NeedMemory(void)
{
    if (!MessageBuf && !(MessageBuf = ClearAlloc(5504))) {
        printf(StartupTxtInsufficientMemory);
        Quit(99);
    }
}
