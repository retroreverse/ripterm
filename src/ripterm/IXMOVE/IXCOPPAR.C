/* Copy the parent separator into a branch slot. */

#include <mem.h>

typedef struct {
    int pageSize;
    long root, last, links[2], freePage;
    int levels;
    char info[8];
    long cache;
} IndexFile;

typedef struct {
    long id;
    IndexFile far *file;
} Index;

typedef struct {
    int offset, length;
    long record;
} LeafEntry;

typedef struct {
    int offset, length;
    long record, child;
} Branch;

typedef struct {
    long child, previous, next;
    int count, start;
    union {
        LeafEntry leaf[1];
        Branch branch[1];
    } slots;
} Page;

extern int IxError;
extern int IxErrorSite;
extern int far IxKeyOffset();
extern int far IxParent();
extern Page far * far CacheRead();
extern int far CacheRelease();

int far IxCopyParent(Index far *index, long number, Page far *page, int count)
{
    long parentNo;
    Page far *parent;
    int next, first;
    Branch far *slot;
    char far *from, far *to;
    long cache = index->file->cache;
    int length;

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
