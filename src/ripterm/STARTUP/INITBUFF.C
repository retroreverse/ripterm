/* Init buffers. */

extern long HostBuffer;  /* Host buffer shared across routines */
extern long ClipImage;  /* Clip image shared across routines */
extern int InitBuffersBuf;  /* Working buffer used by InitBuffers */
extern int ClipReady;  /* Clip ready shared across routines */
extern long HelpBuf;  /* Working buffer used by UpdateHelp */
extern char StartupTxtInsufficientMemory[];  /* Display text for InitBuffers */
extern char StartupTxtRiptermHlp[];  /* Display text for InitBuffers */
extern int far printf();
extern int far AllocWork();
extern long far OpenHelp();
extern long far ClearAlloc();

/* Local call target for BCC. The object joiner resolves NeedMemory in its own module. */
int far NeedMemory() { }

/* Initialize buffers. Uses NeedMemory and AllocWork. */
int far InitBuffers(void)
{
    NeedMemory();
    if (!(ClipImage = ClearAlloc((InitBuffersBuf = -4)))) {
    doprintf:;
        printf(StartupTxtInsufficientMemory);
        return 99;
    }
    ClipReady = 0;
    if (!(HostBuffer = ClearAlloc(4096))) {
        goto doprintf;
    }
    if (!(HelpBuf = OpenHelp(StartupTxtRiptermHlp))) {
        printf(StartupTxtInsufficientMemory);
        return 20;
    }
    if (!(AllocWork(32767))) {
        printf(StartupTxtInsufficientMemory);
        return -40;
    }
    return 0;
}
