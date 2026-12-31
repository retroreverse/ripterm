/* Compare the current leaf key with the search key. */

typedef struct {
    int offset, length;  /* Displacement, Data length */
    long record;  /* Record reference */
} LeafEntry;

typedef struct {
    int offset, length;  /* Displacement, Data length */
    long record, child;  /* Record reference, Child page reference */
} Branch;

typedef struct {
    long child, next, prev;  /* Child page reference, Link to the next entry, Link to the preceding entry */
    int count, used;  /* Element count, Used */
    union {
        LeafEntry leaf[1];  /* Leaf */
        Branch branch[1];  /* Branch */
    } slot;
} Page;

typedef struct {
    char header[32];  /* Header */
    void *file;  /* File reference */
} IndexFile;

typedef struct {
    void *next;  /* Link to the next entry */
    IndexFile *owner;  /* Owner */
    int (far *compare)(char *, int, char *, int);  /* Compare callback */
    int flags;  /* Option bits */
    long page;  /* Page */
    int slot;  /* Slot number */
} Index;

extern int IxError, IxErrorSite;  /* Used together in IxAddBuffers */
extern Page *far CacheRead(void *, long);
extern int far CacheRelease(void *, Page *);

/* Compare the current leaf key with the search key. Calls CacheRead and CacheRelease. */
int far IxEqual(Index *index, char *key, int size)
{
    Page *page;  /* Result from CacheRead */
    char *text;  /* Text buffer */
    int len;  /* Data length */
    void *file;  /* Passed to CacheRead */
    int equal;  /* Value returned to the caller */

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
