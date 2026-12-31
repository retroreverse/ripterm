/* Count space used by keys and their directory entries. */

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

int far IxEntrySize(Page *page, int first, int last)
{
    int entries, count, text;

    if (first < 0)
        first = 0;
    if (first > last)
        return 0;
    count = last - first + 1;
    if (page->child == -1L) {
        entries = count * sizeof(LeafEntry);
        text = page->slot.leaf[last].length
             + (page->slot.leaf[last].offset - page->slot.leaf[first].offset);
    } else {
        entries = count * sizeof(Branch);
        text = page->slot.branch[last].length
             + (page->slot.branch[last].offset
                - page->slot.branch[first].offset);
    }
    return entries + text;
}
