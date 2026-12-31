/* Skip deleted records when reading the data file in order. */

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

#include <stdlib.h>

extern int far DbFirst(Database *, Index *);
extern int far DbReadSize(int, long, int *);

/* Handle advance in the record database. Calls DbFirst and DbReadSize. */
int far DbAdvance(Database *db, Index *index)
{
    int size;  /* Passed to abs */

    if (index->state == -2)
        return DbFirst(db, index);
    if (index->state == -3)
        return -3;
    if (DbReadSize(db->handle, index->pos, &size) != 1) {
        DbError = 7;
        return -1;
    }
    for (index->pos += abs(size) + sizeof(int);
         DbReadSize(db->handle, index->pos, &size) == 1;
         index->pos += abs(size) + sizeof(int)) {
        if (size >= 0) {
            index->state = 1;
            return 1;
        }
    }
    index->state = -3;
    return -3;
}
