/* Free images. */

extern char ResourceBuf[];
extern char ResourceBuf2[];
extern char ResourceBuf3[];
extern char ResourceBuf4[];
extern char ResourceBuf5[];
extern char ResourceBuf6[];
extern char ResourceBuf7[];
extern char ResourceBuf8[];
extern char ResourceBuf9[];
extern char ResourceBuf10[];
extern char ResourceBuf11[];
extern char ResourceBuf12[];
extern char ResourceBuf13[];
extern char ResourceBuf14[];
extern int far FreeBlock();

void far FreeImages(void)
{
    FreeBlock(ResourceBuf);
    FreeBlock(ResourceBuf2);
    FreeBlock(ResourceBuf3);
    FreeBlock(ResourceBuf4);
    FreeBlock(ResourceBuf5);
    FreeBlock(ResourceBuf6);
    FreeBlock(ResourceBuf7);
    FreeBlock(ResourceBuf8);
    FreeBlock(ResourceBuf9);
    FreeBlock(ResourceBuf10);
    FreeBlock(ResourceBuf11);
    FreeBlock(ResourceBuf12);
    FreeBlock(ResourceBuf13);
    FreeBlock(ResourceBuf14);
}
