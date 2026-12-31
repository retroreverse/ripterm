/* Build a list of field numbers for the index. */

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
#include <string.h>

extern int far DbCountFields(char *, int);
extern int far DbFieldNumber(char *, char **, int);

/* Build a list of field numbers for the index. Calls DbCountFields and DbFieldNumber. */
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
