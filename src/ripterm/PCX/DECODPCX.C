/* Read each plane in scan line order. */

extern int PcxStride;  /* Pcx stride shared across routines */
extern int PcxHeight;  /* Pcx height shared across routines */
extern char PcxPlanes;  /* Pcx planes shared across routines */
extern int far PcxRow();

/* Local call target for BCC. The object joiner resolves HugeOffset in its own module. */
long far HugeOffset() { }

/* Read each plane in scan line order. Calls PcxRow and HugeOffset. */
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
