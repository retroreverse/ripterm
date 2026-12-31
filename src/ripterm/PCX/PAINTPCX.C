/* Set the palette and draw the image one scan line at a time. */

extern char PcxPlanes, PcxPalette[];
extern unsigned PcxX, PcxY, PcxHeight, PcxStride, PcxOffset;
extern void MapPalette(void *, char *, int);
extern void SetPalette(void *, int);
extern void PlotRow(void *, unsigned, unsigned);

void *HugeOffset(void *image, long distance) { }

void PaintPcx(void *image)
{
    char colors[128];

    MapPalette(colors, PcxPalette, 1 << PcxPlanes);
    SetPalette(colors, 1 << PcxPlanes);
    for (PcxY = 0; PcxY < PcxHeight; PcxY++) {
        PcxOffset = PcxY = PcxX;
        PlotRow(image, PcxStride, PcxOffset);
        image = HugeOffset(image, PcxPlanes * PcxStride);
        PcxOffset = PcxY = PcxX;
        PcxX++;
    }
}
