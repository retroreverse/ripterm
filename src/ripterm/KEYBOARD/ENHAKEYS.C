/* Check the BIOS flag for an enhanced keyboard. */

extern unsigned BiosSegment(void);

/* Check the BIOS flag for an enhanced keyboard. Calls BiosSegment. */
int EnhancedKeys(void)
{
    unsigned char *flags;  /* Option bits */

    flags = (unsigned char *)(((unsigned long)BiosSegment() << 16) + 0x96);
    return (*flags & 0x10) ? 1 : 0;
}
