/* Move keys to the left sibling to make room for an insertion. */

typedef struct {
    int size;
    long root, count, first, last;
    char spare[4];
    int depth;
    char reserved[8];
    void *cache;
} IndexFile;

typedef struct Index {
    struct Index *next;
    IndexFile *file;
    long record;
    int status;
    long page;
    int slot;
    int saved;
    long savedPage;
    int savedSlot;
} Index;

typedef struct {
    char *text;
    int size;
    long record;
    int branch;
    long child;
} Key;

typedef struct {
    long child, prev, next;
    int count, level;
    struct {
        int offset, length;
        long record;
    } key[1];
} Page;

extern int IxParentKey(Index *, Key *, Page *, int);
extern void IxEraseSlot(Page *, int);
extern int IxPutKey(Index *, Key *, long, Page *, int);
extern unsigned IxHandles, IxHandlesSeg;

#include <dos.h>

int IxLeafLeft(Index *index, Key *key, Page *page, int slot, Page *left)
{
    int result;
    Index *p;
    Key moved;
    register int first;
    int status;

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
