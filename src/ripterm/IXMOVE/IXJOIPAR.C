/* Append the separator key from the parent page. */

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

extern int IxError;
extern int IxErrorSite;
extern int far IxMakeSlot();
extern int far IxParent();
extern Page far * far CacheRead();
extern int far CacheRelease();

int far IxJoinParent(Index far *index, Page far *page, Page far *right)
{
    long number;
    Page far *parent;
    long cache = index->file->cache;
    Key key;

    if (IxParent(index, right->child, &number) == -1)
        return -1;
    if (!(parent = CacheRead(cache, number))) {
        IxError = 6;
        IxErrorSite = 35;
        return -1;
    }
    key.text = (char far *)parent + parent->slots.branch[0].offset;
    key.length = parent->slots.branch[0].length;
    key.record = parent->slots.branch[0].record;
    key.kind = 1;
    key.child = right->child;
    IxMakeSlot(index, &key, page, page->count);
    if (CacheRelease(cache, parent) == -1) {
        IxError = 9;
        IxErrorSite = 35;
        return -1;
    }
    return 1;
}
