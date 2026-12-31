/* Flush the indexes of an open database. */

typedef struct Key {
    struct Key far *next;
    int active;
    long field;
    void far *index;
} Key;

typedef struct {
    char header[38];
    Key far *keys;
} Database;

extern Database far *DbList;
extern int DbError;
extern int far IxFlush();
extern int far ChainFind();

int far DbFlush(Database far *db)
{
    int status;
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
