/* Read each plane in scan line order. */

extern int PcxStride;
extern int PcxHeight;
extern char PcxPlanes;
extern int far PcxRow();

long far HugeOffset() { }

int far DecodePcx(long image, long stream)
{
    int i, j;

    i = 0;
    while (((unsigned)i) < (*(unsigned int *)&PcxHeight)) {
        j = 0;
        while (PcxPlanes > j) {
            if ((PcxRow(image, stream)) == (-1)) {
                return 0;
            }
            image = HugeOffset(image, PcxStride, 0);
            j++;
        }
        i++;
    }
    return 1;
}
