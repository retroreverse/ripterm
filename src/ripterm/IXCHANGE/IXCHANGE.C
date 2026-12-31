/* Replace an index key and restore the sort order. */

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

typedef struct {
    int size;  /* Storage size */
    long root;  /* Root */
    char header[26];  /* Header */
    void *file;  /* File reference */
} IndexFile;

typedef struct {
    void *next;  /* Link to the next entry */
    IndexFile *owner;  /* Owner */
    int (far *compare)(char *, int, char *, int);  /* Compare callback */
    int flags;  /* Option bits */
    long page;  /* Page */
    int slot;  /* Slot number */
} Index;

extern int IxError, IxErrorSite;  /* Used together in IxAddBuffers */
extern Page *far CacheRead(void *, long);
extern int far CacheRelease(void *, Page *);

typedef struct {
    char *text;  /* Text buffer */
    int size;  /* Storage size */
    long record;  /* Record reference */
    int flags;  /* Option bits */
    long child;  /* Child page reference */
} Key;

extern int IxOperation;  /* Index operation shared across routines */
extern int far IxValid(), far IxValidFile(), far IxKeyFits();
extern int far IxCompareRecord(), far IxCheckKey(), far IxStep();
extern int far IxKeySpace(), far IxSpaceNeeded(), far CacheWrite();
extern int far IxDropKey(), far IxPutKey(), far IxDelete(), far IxAdd();

/* Replace an index key and restore the sort order. Uses IxValid and CacheWrite. */
int far IxChange(Index *index, char *old, int len, long record,
                 char *text, int size, long replacement, int flags)
{
    long from;  /* From */
    int first;  /* First */
    long to;  /* To */
    int slot;  /* Slot number */
    Page *page;  /* Result from CacheRead */
    void *file;  /* Passed to CacheRead */
    Key key;  /* Key code */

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
