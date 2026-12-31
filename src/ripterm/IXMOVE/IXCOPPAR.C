/* Copy the parent separator into a branch slot. */

#include <mem.h>

typedef struct {
    int pageSize;  /* Page size */
    long root, last, links[2], freePage;  /* Root, Last, Links, Free page */
    int levels;  /* Levels */
    char info[8];  /* Info */
    long cache;  /* Cache */
} IndexFile;

typedef struct {
    long id;  /* Identifier */
    IndexFile far *file;  /* File reference */
} Index;

typedef struct {
    int offset, length;  /* Displacement, Data length */
    long record;  /* Record reference */
} LeafEntry;

typedef struct {
    int offset, length;  /* Displacement, Data length */
    long record, child;  /* Record reference, Child page reference */
} Branch;

typedef struct {
    long child, previous, next;  /* Child page reference, Previous, Link to the next entry */
    int count, start;  /* Element count, Starting position */
    union {
        LeafEntry leaf[1];  /* Leaf */
        Branch branch[1];  /* Branch */
    } slots;
} Page;

extern int IxError;  /* Index error shared across routines */
extern int IxErrorSite;  /* Index error site shared across routines */
extern int far IxKeyOffset();
extern int far IxParent();
extern Page far * far CacheRead();
extern int far CacheRelease();

/* Copy the parent separator into a branch slot. Uses IxParent and CacheRelease. */
int far IxCopyParent(Index far *index, long number, Page far *page, int count)
{
    long parentNo;  /* Parent no */
    Page far *parent;  /* Result from CacheRead */
    int next, first;  /* Link to the next entry, First */
    Branch far *slot;  /* Base address for indexed access */
    char far *from, far *to;  /* From, Passed to memmove */
    long cache = index->file->cache;  /* Passed to CacheRead */
    int length;  /* Data length */

    if (IxParent(index, number, &parentNo) == -1)
        return -1;
    if (!(parent = CacheRead(cache, parentNo))) {
        IxError = 6;
        IxErrorSite = 36;
        return -1;
    }
    first = count - 1;
    next = first + 1;
    slot = &page->slots.branch[first];
    slot->length = parent->slots.branch[0].length;
    slot->record = parent->slots.branch[0].record;
    slot->child = page->child;
    if (page->count > 0 && IxKeyOffset(index, parent, 0, page, next) == 1) {
        slot->offset = slot[1].offset;
    } else {
        length = parent->slots.branch[0].length;
        slot->offset = page->start - length;
        from = (char far *)parent + parent->slots.branch[0].offset;
        to = (char far *)page + slot->offset;
        memmove(to, from, length);
        page->start -= length;
    }
    page->count++;
    if (CacheRelease(cache, parent) == -1) {
        IxError = 9;
        IxErrorSite = 36;
        return -1;
    }
    return 1;
}
