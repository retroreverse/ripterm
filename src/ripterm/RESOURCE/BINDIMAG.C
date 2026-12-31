/* Bind images. */

extern long ResourceBuf;  /* Working buffer used by BindImages */
extern long ResourceBuf2;  /* Working buffer used by BindImages */
extern long ResourceBuf3;  /* Working buffer used by BindImages */
extern long ResourceBuf4;  /* Working buffer used by BindImages */
extern long ResourceBuf5;  /* Working buffer used by BindImages */
extern long ResourceBuf6;  /* Working buffer used by BindImages */
extern long ResourceBuf7;  /* Working buffer used by BindImages */
extern long ResourceBuf8;  /* Working buffer used by BindImages */
extern long ResourceBuf9;  /* Working buffer used by BindImages */
extern long ResourceBuf10;  /* Working buffer used by BindImages */
extern long ResourceBuf11;  /* Working buffer used by BindImages */
extern long ResourceBuf12;  /* Working buffer used by BindImages */
extern long ResourceBuf13;  /* Working buffer used by BindImages */
extern long ResourceBuf14;  /* Working buffer used by BindImages */
extern long BindImagesBuf;  /* Working buffer used by BindImages */
extern long BindImagesBuf2;  /* Working buffer used by BindImages */
extern long BindImagesBuf3;  /* Working buffer used by BindImages */
extern long BindImagesBuf4;  /* Working buffer used by BindImages */
extern long BindImagesBuf5;  /* Working buffer used by BindImages */
extern long BindImagesBuf6;  /* Working buffer used by BindImages */
extern long BindImagesBuf7;  /* Working buffer used by BindImages */
extern long BindImagesBuf8;  /* Working buffer used by BindImages */
extern long BindImagesBuf9;  /* Working buffer used by BindImages */
extern long BindImagesBuf10;  /* Working buffer used by BindImages */
extern long BindImagesBuf11;  /* Working buffer used by BindImages */
extern long BindImagesBuf12;  /* Working buffer used by BindImages */
extern long BindImagesBuf13;  /* Working buffer used by BindImages */
extern long BindImagesBuf14;  /* Working buffer used by BindImages */

/* Bind images. Called by ReadResources. */
void far BindImages(void)
{
    BindImagesBuf = ResourceBuf14;
    BindImagesBuf2 = ResourceBuf13;
    BindImagesBuf3 = ResourceBuf12;
    BindImagesBuf4 = ResourceBuf11;
    BindImagesBuf5 = ResourceBuf10;
    BindImagesBuf6 = ResourceBuf9;
    BindImagesBuf7 = ResourceBuf8;
    BindImagesBuf8 = ResourceBuf7;
    BindImagesBuf9 = ResourceBuf6;
    BindImagesBuf10 = ResourceBuf5;
    BindImagesBuf11 = ResourceBuf4;
    BindImagesBuf12 = ResourceBuf3;
    BindImagesBuf13 = ResourceBuf2;
    BindImagesBuf14 = ResourceBuf;
}
