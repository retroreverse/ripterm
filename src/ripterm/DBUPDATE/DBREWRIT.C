/* Rewrite a record and return unused space to the free list. */

typedef struct {
    char header[8];  /* Header */
    int handle, fields;  /* Resource handle, Fields */
} Database;

extern int far DbWriteData();
extern int far DbFree();

/* Handle rewrite in the record database. Calls DbWriteData and DbFree. */
int far DbRewrite(Database far *db, void far *record, long far *lengths,
                  long position, int size, int capacity)
{
    long tail;  /* Queue tail */
    int unused;

    if (size + sizeof(int) >= capacity)
        size = capacity;
    if (DbWriteData(db->handle, position, size, db->fields, record, lengths) !=
        1)
        return -1;
    if (size != capacity) {
        tail = position + size + 2L;
        unused = capacity - sizeof(int) - size;
        return DbFree(db, tail, unused);
    }
    return 1;
}
