/* Move branch keys into the right page. */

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

typedef struct {
    char far *text;  /* Text buffer */
    int length;  /* Data length */
    long record;  /* Record reference */
    int kind;  /* Kind */
    long child;  /* Child page reference */
} Key;

extern int far IxParentKey();
extern int far IxEraseSlot();
extern int far IxMakeSlot();

/* Move branch keys into the right page. Uses IxParentKey and IxEraseSlot. */
int far IxBranchRight(Index far *index, Key far *key, Page far *page,
                      int slot, Page far *right)
{
    int i, result = 1, status;  /* Value returned to the caller */
    Key move;  /* Move */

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
