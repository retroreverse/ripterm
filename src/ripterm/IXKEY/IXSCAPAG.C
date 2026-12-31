/* Binary search a B-tree page for a key and record number. */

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

int far IxCompareRecord() {}

int far IxScanPage(char far *index, char far *key, int length, long record,
                   Page far *page, int far *pos)
{
    int mid, low, high, cmp;
    LeafEntry far *leaf;
    Branch far *branch;

    *pos = 0;
    if (page->count <= 0)
        return 1;
    low = 0;
    high = page->count - 1;
    if (page->child == -1L) {
        while (high >= low) {
            mid = (high + low) / 2;
            leaf = &page->slot.leaf[mid];
            cmp = IxCompareRecord(index, key, length, record,
                                  (char far *)page + leaf->offset,
                                  leaf->length, leaf->record);
            switch (cmp) {
            case -1:
                high = mid - 1;
                break;
            case 1:
                low = mid + 1;
                break;
            case 0:
                *pos = mid;
                return 0;
            }
        }
    } else {
        while (high >= low) {
            mid = (high + low) / 2;
            branch = &page->slot.branch[mid];
            cmp = IxCompareRecord(index, key, length, record,
                                  (char far *)page + branch->offset,
                                  branch->length, branch->record);
            switch (cmp) {
            case -1:
                high = mid - 1;
                break;
            case 1:
                low = mid + 1;
                break;
            case 0:
                *pos = mid;
                return 0;
            }
        }
    }
    if (cmp == 1)
        mid++;
    if (mid < page->count) {
        if (page->child == -1L) {
            leaf = &page->slot.leaf[mid];
            cmp = IxCompareRecord(index, key, length, record,
                                  (char far *)page + leaf->offset,
                                  leaf->length, leaf->record);
        } else {
            branch = &page->slot.branch[mid];
            cmp = IxCompareRecord(index, key, length, record,
                                  (char far *)page + branch->offset,
                                  branch->length, branch->record);
        }
    }
    *pos = mid;
    return cmp;
}
