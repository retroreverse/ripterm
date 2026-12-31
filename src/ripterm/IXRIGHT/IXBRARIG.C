/* Move branch keys into the right page. */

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

typedef struct {
    char far *text;
    int length;
    long record;
    int kind;
    long child;
} Key;

extern int far IxParentKey();
extern int far IxEraseSlot();
extern int far IxMakeSlot();

int far IxBranchRight(Index far *index, Key far *key, Page far *page,
                      int slot, Page far *right)
{
    int i, result = 1, status;
    Key move;

    for (i = page->count - 1; i >= slot; --i) {
        move.text = (char far *)page + page->slots.branch[i].offset;
        move.length = page->slots.branch[i].length;
        move.record = page->slots.branch[i].record;
        move.kind = key->kind;
        move.child = page->slots.branch[i].child;
        if ((status = IxParentKey(index, &move, right, -1)) == -1)
            return -1;
        if (status == 1)
            break;
        if (IxMakeSlot(index, &move, right, -1) == -1)
            return -1;
        IxEraseSlot(page, i);
        result = 4;
        if ((status = IxParentKey(index, key, page, slot)) == -1)
            return -1;
        if (!status) {
            if (IxMakeSlot(index, key, page, slot) == -1)
                return -1;
            result = 5;
            break;
        }
    }
    if (result != 5 && page->count == slot) {
        if ((status = IxParentKey(index, key, right, -1)) == -1)
            return -1;
        if (!status) {
            if (IxMakeSlot(index, key, right, -1) == -1)
                return -1;
            result = 5;
        }
    }
    return result;
}
