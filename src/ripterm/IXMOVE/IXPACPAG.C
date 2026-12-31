/* Compact key strings after moving the last slots. */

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


/* Compact key strings after moving the last slots. Calls memmove and memset. */
void far IxPackPage(Index far *index, Page far *page, int count)
{
    register int i;
    int length;  /* Data length */
    int last = page->count - count - 1;  /* Last */
    char far *from, far *to;  /* Passed to memset, Passed to memmove */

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
