/* Replace an index key and restore the sort order. */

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

typedef struct {
    int size;
    long root;
    char header[26];
    void *file;
} IndexFile;

typedef struct {
    void *next;
    IndexFile *owner;
    int (far *compare)(char *, int, char *, int);
    int flags;
    long page;
    int slot;
} Index;

extern int IxError, IxErrorSite;
extern Page *far CacheRead(void *, long);
extern int far CacheRelease(void *, Page *);

typedef struct {
    char *text;
    int size;
    long record;
    int flags;
    long child;
} Key;

extern int IxOperation;
extern int far IxValid(), far IxValidFile(), far IxKeyFits();
extern int far IxCompareRecord(), far IxCheckKey(), far IxStep();
extern int far IxKeySpace(), far IxSpaceNeeded(), far CacheWrite();
extern int far IxDropKey(), far IxPutKey(), far IxDelete(), far IxAdd();

int far IxChange(Index *index, char *old, int len, long record,
                 char *text, int size, long replacement, int flags)
{
    long from;
    int first;
    long to;
    int slot;
    Page *page;
    void *file;
    Key key;

    file = index->owner->file;
    IxOperation = 16;
    if (!IxValid(index) || !IxValidFile(index->owner) || !IxKeyFits(size))
        return -1;

    if (!IxCompareRecord(index, old, len, record, text, size, replacement)) {
        if (index->flags == 1) {
            if (IxCheckKey(index, old, len, record, &from, &first) == 2) {
                if (index->page == from && index->slot == first) {
                    if (IxStep(index) == -1)
                        return -1;
                } else
                    return 1;
            } else
                return -1;
        }
        return 1;
    }
    if (IxCheckKey(index, text, size, replacement, &to, &slot) != 3) {
        IxError = 18;
        IxErrorSite = 21;
        return -1;
    }
    key.text = text;
    key.size = size;
    key.record = replacement;
    key.flags = flags;
    if (!(page = CacheRead(file, to))) {
        IxError = 6;
        IxErrorSite = 20;
        return -1;
    }
    if (IxKeySpace(index, &key, page, slot) == 1) {
        CacheRelease(file, page);
        IxError = 17;
        IxErrorSite = 21;
        return -1;
    }
    if (IxCheckKey(index, old, len, record, &from, &first) != 2)
        return -1;
    if (from == to) {
        IxDropKey(index, from, page, first);
        if (first < slot)
            slot--;
    } else {
        if (IxDelete(index, old, len, record) != 1)
            goto failed;
        IxOperation = 16;
    }
    if (from == to &&
        IxSpaceNeeded(index, &key, page, slot, 0, page->count - 1) == 1)
        IxPutKey(index, &key, to, page, slot);
    else {
        if (IxAdd(index, text, size, replacement, flags) != 1) {
failed:
            IxOperation = 16;
            CacheRelease(file, page);
            return -1;
        }
        IxOperation = 16;
    }
    if (from == to)
        CacheWrite(file, page, 0);
    else
        CacheRelease(file, page);
    return 1;
}
