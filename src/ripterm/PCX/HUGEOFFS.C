/* Advance an image pointer by a long displacement. */

#include <dos.h>

void *HugeOffset(void *image, long distance)
{
    unsigned segment = FP_SEG(image);
    unsigned offset = FP_OFF(image);

    segment += offset >> 4;
    offset &= 15;
    offset += (unsigned)distance & 15;
    segment += distance / 16;
    FP_SEG(image) = segment;
    FP_OFF(image) = offset;
    return image;
}
