/* Skip deleted records when reading the data file in order. */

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

#include <stdlib.h>

extern int far DbFirst(Database *, Index *);
extern int far DbReadSize(int, long, int *);

int far DbAdvance(Database *db, Index *index)
{
    int size;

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
