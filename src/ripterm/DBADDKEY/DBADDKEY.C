/* Add the record to each active index. */

typedef struct Key {
    struct Key far *next;
    int active;
} Key;

typedef struct {
    char header[38];
    Key far *keys;
} Database;

extern int far DbAddKey();

int far DbAddKeys(Database far *db, void far *record, long position)
{
    int status = 1;
    Key far *key;

    for (key = db->keys; key; key = key->next) {
        if (key->active) {
            if (DbAddKey(key, record, position) != 1)
                status = -1;
        }
    }
    return status;
}
