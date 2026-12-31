/* Build a list of field numbers for the index. */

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
#include <string.h>

extern int far DbCountFields(char *, int);
extern int far DbFieldNumber(char *, char **, int);

int far DbParseSpec(Database *db, char *spec, int size, Index *index)
{
    int i;

    spec++;
    size--;
    do {
        size--;
    } while (*spec++);

    if (!index->type) {
        index->count = db->count;
        if (!(index->fields = malloc(index->count * sizeof(int)))) {
            DbError = 5;
            return -1;
        }
        for (i = 0; i < index->count; i++)
            index->fields[i] = i;
    } else {
        index->count = DbCountFields(spec, size);
        if (!(index->fields = malloc(index->count * sizeof(int)))) {
            DbError = 5;
            return -1;
        }
        for (i = 0; i < index->count; i++) {
            if ((index->fields[i] =
                 DbFieldNumber(spec, db->fields, db->count)) == -1) {
                DbError = 12;
                return -1;
            }
            spec += strlen(spec) + 1;
        }
    }
    return 1;
}
