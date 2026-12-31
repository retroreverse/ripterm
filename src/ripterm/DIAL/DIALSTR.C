/* Use the default prefix and suffix for unassigned entries. */

extern char PrefixA[];
extern char SuffixA[];
extern char DialPrefix;
extern char DialSuffix;
extern char DialFmtSSS[];
extern char DialCommandBuf[];
extern int far sprintf();

long far DialString(char far *entry, long number)
{
    int prefix, suffix;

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
