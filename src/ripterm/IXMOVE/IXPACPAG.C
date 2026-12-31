/* Compact key strings after moving the last slots. */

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


void far IxPackPage(Index far *index, Page far *page, int count)
{
    register int i;
    int length;
    int last = page->count - count - 1;
    char far *from, far *to;

    if (page->child == -1L) {
        from = (char far *)page + page->slots.leaf[0].offset;
        if (last < 0)
            length = 0;
        else {
            length = page->slots.leaf[last].length +
                     (page->slots.leaf[last].offset -
                         page->slots.leaf[0].offset);
        }
    } else {
        from = (char far *)page + page->slots.branch[0].offset;
        if (last < 0)
            length = 0;
        else {
            length = page->slots.branch[last].length +
                     (page->slots.branch[last].offset -
                         page->slots.branch[0].offset);
        }
    }
    page->start = index->file->pageSize - length;
    to = (char far *)page + page->start;
    memmove(to, from, length);
    length = to - from;
    memset(from, 0, length);
    if (page->child == -1L) {
        for (i = 0; i <= last; i++)
            page->slots.leaf[i].offset += length;
        from = (char far *)&page->slots.leaf[last + 1];
        length = count * 8;
    } else {
        for (i = 0; i <= last; i++)
            page->slots.branch[i].offset += length;
        from = (char far *)&page->slots.branch[last + 1];
        length = count * 12;
    }
    memset(from, 0, length);
    page->count -= count;
}
