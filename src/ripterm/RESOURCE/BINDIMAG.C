/* Bind images. */

extern long ResourceBuf;
extern long ResourceBuf2;
extern long ResourceBuf3;
extern long ResourceBuf4;
extern long ResourceBuf5;
extern long ResourceBuf6;
extern long ResourceBuf7;
extern long ResourceBuf8;
extern long ResourceBuf9;
extern long ResourceBuf10;
extern long ResourceBuf11;
extern long ResourceBuf12;
extern long ResourceBuf13;
extern long ResourceBuf14;
extern long BindImagesBuf;
extern long BindImagesBuf2;
extern long BindImagesBuf3;
extern long BindImagesBuf4;
extern long BindImagesBuf5;
extern long BindImagesBuf6;
extern long BindImagesBuf7;
extern long BindImagesBuf8;
extern long BindImagesBuf9;
extern long BindImagesBuf10;
extern long BindImagesBuf11;
extern long BindImagesBuf12;
extern long BindImagesBuf13;
extern long BindImagesBuf14;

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
