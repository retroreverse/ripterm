/* Close the gap after joining the first slots. */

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


void far IxPackJoin(Index far *index, Page far *page, int count)
{
    int length;
    char far *from, far *to;

    if (page->child == -1L) {
        from = (char far *)page + page->start;
        if (page->count == count)
            length = index->file->pageSize;
        else
            length = page->slots.leaf[count].offset;
        length -= page->start;
        memset(from, 0, length);
        page->start += length;
        from = (char far *)&page->slots.leaf[count];
        to = (char far *)&page->slots.leaf[0];
        length = (page->count - count) * 8;
        memmove(to, from, length);
        length = from - to;
        from = (char far *)&page->slots.leaf[page->count - count];
        memset(from, 0, length);
        page->count -= count;
    } else {
        from = (char far *)page + page->start;
        if (page->count == count - 1)
            length = index->file->pageSize;
        else
            length = page->slots.branch[count - 1].offset;
        length -= page->start;
        memset(from, 0, length);
        page->start += length;
        from = (char far *)&page->slots.branch[count - 1];
        to = (char far *)&page->slots.branch[0];
        length = (page->count - (count - 1)) * 12;
        memmove(to, from, length);
        length = from - to;
        from = (char far *)&page->slots.branch[page->count - (count - 1)];
        memset(from, 0, length);
        page->count -= count - 1;
    }
}
