/* Check the BIOS flag for an enhanced keyboard. */

extern unsigned BiosSegment(void);

int EnhancedKeys(void)
{
    unsigned char *flags;

    flags = (unsigned char *)(((unsigned long)BiosSegment() << 16) + 0x96);
    return (*flags & 0x10) ? 1 : 0;
}
