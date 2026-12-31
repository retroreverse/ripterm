/* Check whether a page has room for a new key. */

typedef struct {
    int pageSize;  /* Page size */
} IxFile;

typedef struct {
    int flags;  /* Option bits */
    int spare;  /* Spare */
    IxFile far *file;  /* File reference */
} IxHandle;

typedef struct {
    long record;  /* Record reference */
    int length;  /* Data length */
} IxKey;

typedef struct {
    long child;  /* Child page reference */
} IxPage;

extern int far IxKeySize();

/* Local call target for BCC. The object joiner resolves IxEntrySize in its own module. */
int far IxEntrySize() {}

/* Check whether a page has room for a new key. Calls IxEntrySize and IxKeySize. */
int far IxSpaceNeeded(IxHandle far *handle, IxKey far *key,
                      IxPage far *page, int pos, int first, int last)
{
    register int needed;  /* Needed */
    int avail, prevMatch, nextMatch;  /* Avail, Previous match, Next match */

    avail = handle->file->pageSize - 16u - IxEntrySize(page, first, last);
    if (page->child == -1L)
        needed = 8;
    else
        needed = 12;
    if (first <= last && pos >= first && pos <= last + 1) {
        if (pos > first && IxKeySize(handle, key, page, pos - 1) == 1)
            prevMatch = 1;
        else
            prevMatch = 0;
        if (pos <= last && IxKeySize(handle, key, page, pos) == 1)
            nextMatch = 1;
        else
            nextMatch = 0;
        if (!prevMatch && !nextMatch)
            needed += key->length;
    } else {
        needed += key->length;
    }
    return avail >= needed;
}
