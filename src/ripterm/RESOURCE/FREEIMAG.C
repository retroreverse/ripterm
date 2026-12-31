/* Free images. */

extern char ResourceBuf[];  /* Working buffer used by BindImages */
extern char ResourceBuf2[];  /* Working buffer used by BindImages */
extern char ResourceBuf3[];  /* Working buffer used by BindImages */
extern char ResourceBuf4[];  /* Working buffer used by BindImages */
extern char ResourceBuf5[];  /* Working buffer used by BindImages */
extern char ResourceBuf6[];  /* Working buffer used by BindImages */
extern char ResourceBuf7[];  /* Working buffer used by BindImages */
extern char ResourceBuf8[];  /* Working buffer used by BindImages */
extern char ResourceBuf9[];  /* Working buffer used by BindImages */
extern char ResourceBuf10[];  /* Working buffer used by BindImages */
extern char ResourceBuf11[];  /* Working buffer used by BindImages */
extern char ResourceBuf12[];  /* Working buffer used by BindImages */
extern char ResourceBuf13[];  /* Working buffer used by BindImages */
extern char ResourceBuf14[];  /* Working buffer used by BindImages */
extern int far FreeBlock();

/* Free images. Calls FreeBlock. */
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
