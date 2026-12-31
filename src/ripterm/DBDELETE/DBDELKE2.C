/* Remove the record from each index. */

typedef struct Index {
    struct Index far *next;
    int kind;
} Index;

typedef struct {
    char header[38];
    Index far *first;
} Database;

extern int far DbAdvance();

int far DbDeleteKey() { }

int far DbDeleteKeys(Database far *db, long record, long key)
{
    int result = 1;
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
