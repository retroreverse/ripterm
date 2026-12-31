/* Move to the next record in the selected index. */

typedef struct {
    void *next, *file;  /* Link to the next entry, File reference */
    int handle, count;  /* Resource handle, Element count */
    char **fields;  /* Fields */
    char info[8];  /* Info */
    void *indexFile;  /* Index file */
    char spare[10];  /* Spare */
    void *indexes;  /* Indexes */
} Database;

typedef struct {
    void *next;  /* Link to the next entry */
    int type;  /* Type code */
    char *name;  /* Name string */
    void *handle;  /* Resource handle */
    Database *db;  /* Database */
    int count, *fields;  /* Element count, Fields */
    int state;  /* State */
    long pos;  /* Current position */
} Index;

extern int DbError;  /* Database error shared across routines */

extern Database *DbList;  /* Database list shared across routines */
extern int far ChainFind(void *, void *);
extern int far DbFirst(Database *, Index *);
extern int far DbAdvance(Database *, Index *);
extern int far IxNext(void *, long *);
extern int far DbKeyType(void *, int);

/* Move to the next record in the selected index. Uses ChainFind and DbKeyType. */
int far DbNext(Database *db, Index *index)
{
    long pos;  /* Current position */
    int status;  /* Result from IxNext */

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
