/* Move keys to the left sibling to make room for an insertion. */

typedef struct {
    int size;  /* Storage size */
    long root, count, first, last;  /* Root, Element count, First, Last */
    char spare[4];  /* Spare */
    int depth;  /* Depth */
    char reserved[8];  /* Reserved */
    void *cache;  /* Cache */
} IndexFile;

typedef struct Index {
    struct Index *next;  /* Link to the next entry */
    IndexFile *file;  /* File reference */
    long record;  /* Record reference */
    int status;  /* Operation status */
    long page;  /* Page */
    int slot;  /* Slot number */
    int saved;  /* Saved */
    long savedPage;  /* Saved page */
    int savedSlot;  /* Saved slot */
} Index;

typedef struct {
    char *text;  /* Text buffer */
    int size;  /* Storage size */
    long record;  /* Record reference */
    int branch;  /* Branch */
    long child;  /* Child page reference */
} Key;

typedef struct {
    long child, prev, next;  /* Child page reference, Link to the preceding entry, Link to the next entry */
    int count, level;  /* Element count, Level */
    struct {
        int offset, length;  /* Displacement, Data length */
        long record;  /* Record reference */
    } key[1];
} Page;

extern int IxParentKey(Index *, Key *, Page *, int);
extern void IxEraseSlot(Page *, int);
extern int IxPutKey(Index *, Key *, long, Page *, int);
extern unsigned IxHandles, IxHandlesSeg;  /* Used together in IxDone */

#include <dos.h>

/* Move keys to the left sibling to make room for an insertion. Called by IxMoveLeft. */
int IxLeafLeft(Index *index, Key *key, Page *page, int slot, Page *left)
{
    int result;  /* Value returned to the caller */
    Index *p;
    Key moved;  /* Moved */
    register int first;  /* First */
    int status;  /* Result from IxParentKey */

    result = 1;
    first = 0;
    while (first < slot) {
        moved.text = (char *)page + page->key[first].offset;
        moved.size = page->key[first].length;
        moved.record = page->key[first].record;
        moved.branch = 1;
        if ((status = IxParentKey(index, &moved, left, left->count)) == -1)
            return -1;
        if (status == 1)
            break;
        if (IxPutKey(index, &moved, page->prev, left, left->count) == -1)
            return -1;
        IxEraseSlot(page, 0);
        for (p = MK_FP(IxHandlesSeg, IxHandles); p; p = p->next) {
            if (p->file == index->file) {
                if (p->page == left->next) {
                    if (!p->slot) {
                        p->page = page->prev;
                        p->slot = left->count - 1;
                    } else
                        p->slot--;
                }
                if (p->savedPage == left->next) {
                    if (!p->savedSlot) {
                        p->savedPage = page->prev;
                        p->savedSlot = left->count - 1;
                    } else
                        p->savedSlot--;
                }
            }
        }
        result = 4;
        slot--;
        if ((status = IxParentKey(index, key, page, slot)) == -1)
            return -1;
        if (!status) {
            if (IxPutKey(index, key, left->next, page, slot) == -1)
                return -1;
            result = 5;
            break;
        }
    }
    if (result != 5 && !slot) {
        if ((status = IxParentKey(index, key, left, left->count)) == -1)
            return -1;
        if (!status) {
            if (IxPutKey(index, key, page->prev, left, left->count) == -1)
                return -1;
            result = 5;
        }
    }
    return result;
}
