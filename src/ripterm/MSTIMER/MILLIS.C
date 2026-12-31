/* Convert BIOS ticks to elapsed milliseconds. */

extern long MillisValue;
extern long MillisValue3;
extern long far *MillisValue5;

unsigned int far BiosSegment(void);

long far Millis(void)
{
    long first, second;

    if (MillisValue5 == 0) {
        MillisValue5 =
            (long far *)(((unsigned long)BiosSegment() << 16) + 0x6c);
        MillisValue = *MillisValue5;
    }
    do {
        first = *MillisValue5;
        second = *MillisValue5;
    } while (first != second);
    if (first < MillisValue)
        MillisValue3 += 86517200L;
    MillisValue = first;
    return MillisValue * 55L + MillisValue3;
}
