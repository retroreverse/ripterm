/* Search entry. */

extern long far FindNoCase();

/* Search entry. Calls FindNoCase. */
int far SearchEntry(char far *entry, long text)
{
    if (FindNoCase(entry, text) || FindNoCase(entry + 25, text) ||
        FindNoCase(entry + 59, text)) {
        return 1;
    }
    return 0;
}
