/* Remove the record from each index. */

typedef struct Index {
    struct Index far *next;  /* Link to the next entry */
    int kind;  /* Kind */
} Index;

typedef struct {
    char header[38];  /* Header */
    Index far *first;  /* First */
} Database;

extern int far DbAdvance();

/* Local call target for BCC. The object joiner resolves DbDeleteKey in its own module. */
int far DbDeleteKey() { }

/* Remove the record from each index. Calls DbAdvance and DbDeleteKey. */
int far DbDeleteKeys(Database far *db, long record, long key)
{
    int result = 1;  /* Value returned to the caller */
    Index far *index;

    for (index = db->first; index; index = index->next) {
        if (!index->kind) {
            if (DbAdvance(db, index) == -1)
                result = -1;
        } else {
            if (DbDeleteKey(index, record, key) == -1)
                result = -1;
        }
    }
    return result;
}
