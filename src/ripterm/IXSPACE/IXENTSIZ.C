/* Count space used by keys and their directory entries. */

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

/* Count space used by keys and their directory entries. */
int far IxEntrySize(Page *page, int first, int last)
{
    int entries, count, text;  /* Entries, Element count, Text buffer */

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
