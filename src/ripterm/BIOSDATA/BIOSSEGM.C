/* BIOS data area. */

extern int BiosSegmentValue;  /* Referenced by BiosSegment */
extern int BiosData;  /* Referenced by BiosSegment */

/* BIOS segment. Return BiosData. */
int far BiosSegment(void)
{
    if (BiosSegmentValue) {
        BiosData = 64;
        BiosSegmentValue = 0;
    }
    return BiosData;
}
