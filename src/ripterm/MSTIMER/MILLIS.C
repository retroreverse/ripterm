/* Convert BIOS ticks to elapsed milliseconds. */

extern long MillisValue;  /* Referenced by Millis */
extern long MillisValue3;  /* Referenced by Millis */
extern long far *MillisValue5;  /* Referenced by Millis */

unsigned int far BiosSegment(void);

/* Convert BIOS ticks to elapsed milliseconds. Calls BiosSegment. */
long far Millis(void)
{
    long first, second;  /* First, Second */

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
