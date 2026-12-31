/* Add the record to each active index. */

typedef struct Key {
    struct Key far *next;  /* Link to the next entry */
    int active;  /* Active */
} Key;

typedef struct {
    char header[38];  /* Header */
    Key far *keys;  /* Keys */
} Database;

extern int far DbAddKey();

/* Add the record to each active index. Calls DbAddKey. */
int far DbAddKeys(Database far *db, void far *record, long position)
{
    int status = 1;  /* Value returned to the caller */
    Key far *key;

    for (key = db->keys; key; key = key->next) {
        if (key->active) {
            if (DbAddKey(key, record, position) != 1)
                status = -1;
        }
    }
    return status;
}
