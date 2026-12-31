/* Check both neighbors for a key that can share the slot. */

typedef struct {
    char *text;
    int length;
    long record;
    int flags;
} Key;

typedef struct {
    long child, next, prev;
    int count;
} Page;

extern int far IxKeySize(void *, Key *, Page *, int);

int far IxKeySpace(void *index, Key *key, Page *page, int slot)
{
    if (slot < page->count && IxKeySize(index, key, page, slot) == 1) {
        if (!key->flags)
            return 1;
        else
            return 0;
    } else {
        slot--;
        if (slot > 0 && IxKeySize(index, key, page, slot) == 1) {
            if (!key->flags)
                return 1;
            else
                return 0;
        }
    }
    return 0;
}
