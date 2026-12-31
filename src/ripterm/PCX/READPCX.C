/* Read and display a PCX image. */

#include <stdio.h>
#include <alloc.h>

extern char PcxTxtRb[], PcxBuffer[], PcxPlanes;
extern unsigned ReadPcxValue, ReadPcxValue2, ReadPcxValue3;
extern unsigned ReadPcxValue4, ReadPcxBuf, ReadPcxBuf2;
extern unsigned PcxHeight, PcxStride;
extern int DecodePcx(void *, FILE *);
extern void InitScanLines(void);
extern void PaintPcx(void *);

int ReadPcx(char *name)
{
    FILE *file;
    void *image;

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
