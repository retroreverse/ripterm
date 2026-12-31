/* BIOS data area. */

extern int BiosSegmentValue;
extern int BiosData;

int far BiosSegment(void)
{
    if (BiosSegmentValue) {
        BiosData = 64;
        BiosSegmentValue = 0;
    }
    return BiosData;
}
