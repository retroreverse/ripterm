/* Flush the indexes of an open database. */

typedef struct Key {
    struct Key far *next;  /* Link to the next entry */
    int active;  /* Active */
    long field;  /* Field */
    void far *index;  /* Entry index */
} Key;

typedef struct {
    char header[38];  /* Header */
    Key far *keys;  /* Keys */
} Database;

extern Database far *DbList;  /* Database list shared across routines */
extern int DbError;  /* Database error shared across routines */
extern int far IxFlush();
extern int far ChainFind();

/* Flush the indexes of an open database. Calls ChainFind and IxFlush. */
int far DbFlush(Database far *db)
{
    int status;  /* Value returned to the caller */
    Key far *key;

    DbError = 0;
    if (!ChainFind(&DbList, db)) {
        DbError = 1;
        return -1;
    }
    status = 1;
    for (key = db->keys; key; key = key->next) {
        if (key->active) {
            if (IxFlush(key->index) != 1) {
                DbError = 9;
                status = -1;
            }
        }
    }
    return status;
}
