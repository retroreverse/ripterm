/* Check whether a page has room for a new key. */

typedef struct {
    int pageSize;
} IxFile;

typedef struct {
    int flags;
    int spare;
    IxFile far *file;
} IxHandle;

typedef struct {
    long record;
    int length;
} IxKey;

typedef struct {
    long child;
} IxPage;

extern int far IxKeySize();

int far IxEntrySize() {}

int far IxSpaceNeeded(IxHandle far *handle, IxKey far *key,
                      IxPage far *page, int pos, int first, int last)
{
    register int needed;
    int avail, prevMatch, nextMatch;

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
