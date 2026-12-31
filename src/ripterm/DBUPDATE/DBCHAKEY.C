/* Update the affected indexes after changing a record. */

typedef struct {
    char far *data;
    int limit, length;
} KeyBuffer;

typedef struct Key {
    struct Key far *next;
    int type;
    long field;
    void far *index;
    char info[10];
    int state;
    long position;
} Key;

extern KeyBuffer DbKeyBuf;
extern int DbKeyLimit, DbError;
extern void far farfree();
extern KeyBuffer far *malloc();
extern int far DbKeyType();
extern int far DbPackKey();
extern int far IxCurrent();
extern int far IxChange();

int far DbChangeKeys(char far *db, long oldRecord, long oldPos, long newRecord,
                     long newPos)
{
    int status, result;
    long position;
    Key far *key;
    KeyBuffer far *before;
    KeyBuffer far *after;

    before = &DbKeyBuf;
    if (!(after = malloc(DbKeyLimit + sizeof(KeyBuffer)))) {
        DbError = 5;
        return -1;
    }
    after->data = (char far *)(after + sizeof(KeyBuffer));
    after->limit = before->limit;
    status = 1;
    for (key = *(Key far **)(db + 38); key; key = key->next) {
        if (!key->type) {
            key->position = newPos;
        valid:
            key->state = 1;
        } else {
            if ((before->length = DbPackKey(key, oldRecord, before->data,
                                            before->limit)) == -1)
                goto failed;
            if ((after->length = DbPackKey(key, newRecord, after->data,
                                           after->limit)) == -1)
                goto failed;
            if (IxChange(key->index, before->data, before->length, oldPos,
                         after->data, after->length, newPos, 1) != 1) {
                DbError = 9;
                status = -1;
            }
            if ((result = IxCurrent(key->index, &position)) == 1)
                goto checkKey;
            if (result == -2 || result == -3) {
                key->state = result;
                continue;
            }
        failed:
            status = -1;
            continue;
        checkKey:
            if (DbKeyType(key->index, key->type) == 1)
                goto valid;
            key->state = -3;
        }
    }
    farfree(after);
    return status;
}
