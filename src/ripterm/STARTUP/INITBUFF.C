/* Init buffers. */

extern long HostBuffer;
extern long ClipImage;
extern int InitBuffersBuf;
extern int ClipReady;
extern long HelpBuf;
extern char StartupTxtInsufficientMemory[];
extern char StartupTxtRiptermHlp[];
extern int far printf();
extern int far AllocWork();
extern long far OpenHelp();
extern long far ClearAlloc();

int far NeedMemory() { }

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
