/* Read and display a PCX image. */

#include <stdio.h>
#include <alloc.h>

extern char PcxTxtRb[], PcxBuffer[], PcxPlanes;  /* Used together in ReadPcx */
extern unsigned ReadPcxValue, ReadPcxValue2, ReadPcxValue3;  /* Used together in ReadPcx */
extern unsigned ReadPcxValue4, ReadPcxBuf, ReadPcxBuf2;  /* Used together in ReadPcx */
extern unsigned PcxHeight, PcxStride;  /* Used together in DecodePcx */
extern int DecodePcx(void *, FILE *);
extern void InitScanLines(void);
extern void PaintPcx(void *);

/* Read and display a PCX image. Uses DecodePcx and PaintPcx. */
int ReadPcx(char *name)
{
    FILE *file;  /* Result from fopen */
    void *image;  /* Result from farmalloc */

    if (!(file = fopen(name, PcxTxtRb)))
        return 0;
    if (fread(PcxBuffer, 1, 128, file) == 128 && *PcxBuffer == 10) {
        ReadPcxValue4 = ReadPcxValue - ReadPcxValue3 + 1;
        PcxHeight = ReadPcxBuf2 - ReadPcxValue2 + 1;
        PcxStride = ReadPcxBuf;
        if (!(image = farmalloc((long)PcxHeight * PcxStride * PcxPlanes)))
            goto close;
        if (DecodePcx(image, file)) {
            InitScanLines();
            PaintPcx(image);
            farfree(image);
            fclose(file);
            return 1;
        }
        farfree(image);
    }
close:
    fclose(file);
    return 0;
}
