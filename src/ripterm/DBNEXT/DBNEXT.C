/* Move to the next record in the selected index. */

typedef struct {
    void *next, *file;
    int handle, count;
    char **fields;
    char info[8];
    void *indexFile;
    char spare[10];
    void *indexes;
} Database;

typedef struct {
    void *next;
    int type;
    char *name;
    void *handle;
    Database *db;
    int count, *fields;
    int state;
    long pos;
} Index;

extern int DbError;

extern Database *DbList;
extern int far ChainFind(void *, void *);
extern int far DbFirst(Database *, Index *);
extern int far DbAdvance(Database *, Index *);
extern int far IxNext(void *, long *);
extern int far DbKeyType(void *, int);

int far DbNext(Database *db, Index *index)
{
    long pos;
    int status;

    DbError = 0;
    if (!ChainFind(&DbList, db)) {
        DbError = 1;
        return -1;
    }
    if (!ChainFind(&db->indexes, index)) {
        DbError = 2;
        return -1;
    }
    if (index->state == -2)
        return DbFirst(db, index);
    if (index->state == -3)
        return -3;
    if (!index->type)
        return DbAdvance(db, index);

    if ((status = IxNext(index->handle, &pos)) != 1) {
        if (status == -2 || status == -3)
            index->state = status;
        else if (status == -1)
            DbError = 9;
        return status;
    } else {
        if ((status = DbKeyType(index->handle, index->type)) == 1) {
            index->state = 1;
            return 1;
        }
        if (!status) {
            index->state = -3;
            return -3;
        }
    }
    return status;
}
