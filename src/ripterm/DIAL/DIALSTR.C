/* Use the default prefix and suffix for unassigned entries. */

extern char PrefixA[];  /* Prefix a shared across routines */
extern char SuffixA[];  /* Suffix a shared across routines */
extern char DialPrefix;  /* Dial prefix shared across routines */
extern char DialSuffix;  /* Dial suffix shared across routines */
extern char DialFmtSSS[];  /* Format template for DialString */
extern char DialCommandBuf[];  /* Working buffer used by DialString */
extern int far sprintf();

/* Use the default prefix and suffix for unassigned entries. Return DialCommandBuf. */
long far DialString(char far *entry, long number)
{
    int prefix, suffix;  /* Local copy of DialPrefix, Local copy of DialSuffix */

    prefix = (*(signed char far *)(entry + 81));
    suffix = (*(signed char far *)(entry + 82));
    if (!prefix) {
        prefix = DialPrefix;
    } else {
        prefix--;
    }
    if (!suffix) {
        suffix = DialSuffix;
    } else {
        suffix--;
    }
    sprintf(DialCommandBuf, DialFmtSSS, &PrefixA[prefix * 36], number,
        &SuffixA[suffix << 4]);
    return DialCommandBuf;
}
