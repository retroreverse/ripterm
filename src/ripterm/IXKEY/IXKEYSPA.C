/* Check both neighbors for a key that can share the slot. */

typedef struct {
    char *text;  /* Text buffer */
    int length;  /* Data length */
    long record;  /* Record reference */
    int flags;  /* Option bits */
} Key;

typedef struct {
    long child, next, prev;  /* Child page reference, Link to the next entry, Link to the preceding entry */
    int count;  /* Element count */
} Page;

extern int far IxKeySize(void *, Key *, Page *, int);

/* Check both neighbors for a key that can share the slot. Calls IxKeySize. */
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
