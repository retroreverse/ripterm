/* Close the gap after joining the first slots. */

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


/* Close the gap after joining the first slots. Calls memset and memmove. */
void far IxPackJoin(Index far *index, Page far *page, int count)
{
    int length;  /* Data length */
    char far *from, far *to;  /* Passed to memset, Passed to memmove */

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
