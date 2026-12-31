/* Compare the current leaf key with the search key. */

typedef struct {
    int offset, length;
    long record;
} LeafEntry;

typedef struct {
    int offset, length;
    long record, child;
} Branch;

typedef struct {
    long child, next, prev;
    int count, used;
    union {
        LeafEntry leaf[1];
        Branch branch[1];
    } slot;
} Page;

typedef struct {
    char header[32];
    void *file;
} IndexFile;

typedef struct {
    void *next;
    IndexFile *owner;
    int (far *compare)(char *, int, char *, int);
    int flags;
    long page;
    int slot;
} Index;

extern int IxError, IxErrorSite;
extern Page *far CacheRead(void *, long);
extern int far CacheRelease(void *, Page *);

int far IxEqual(Index *index, char *key, int size)
{
    Page *page;
    char *text;
    int len;
    void *file;
    int equal;

    file = index->owner->file;
    if (!(page = CacheRead(file, index->page))) {
        IxError = 6;
        IxErrorSite = 19;
        return -1;
    }
    if (index->slot < 0 || index->slot >= page->count) {
        IxError = 16;
        IxErrorSite = 19;
        CacheRelease(file, page);
        return -1;
    }
    text = (char *)page + page->slot.leaf[index->slot].offset;
    len = page->slot.leaf[index->slot].length;
    if (!index->compare(key, size, text, len))
        equal = 1;
    else
        equal = 0;
    CacheRelease(file, page);
    return equal;
}
