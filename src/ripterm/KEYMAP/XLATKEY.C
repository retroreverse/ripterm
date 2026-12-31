/* Combine the BIOS key code with its shift state. */

extern int far toupper();

/* Combine the BIOS key code with its shift state. Calls toupper. */
unsigned long far TranslateKey(unsigned key, unsigned shift)
{
    unsigned long code = key;  /* Value returned to the caller */
    unsigned long ch;  /* Result from toupper */

    shift &= 15;
    ch = key & 255;
    if (ch)
        ch = toupper((int)ch);
    if (shift & 1)
        shift |= 2;
    shift >>= 1;
    if (key == 0xffff)
        return 0;
    if (!key)
        return 0;
    code |= (unsigned long)shift << 16;
    if (ch > 1 && ch < 256 && !(shift & 6) &&
        ch != 27 && ch != 9 && ch != 8)
        code &= ~0x10000UL;
    return code;
}
