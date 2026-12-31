/* Take a free block or extend the data file. */

#include <io.h>

typedef struct {
    void *next, *index;  /* Link to the next entry, Entry index */
    int handle;  /* Resource handle */
    char info[22];  /* Info */
    void *space;  /* Space */
} Database;

extern int DbError;  /* Database error shared across routines */
extern int far DbBestFit(void *, int *, long *);
extern long far DbRemoveBlock(void *, int, long);
extern long far DbSplitBlock(Database *, int, long, int, long);

/* Handle allocate in the record database. Uses DbBestFit and DbSplitBlock. */
long far DbAlloc(Database *db, int *size)
{
    int avail;  /* Avail */
    long pos;  /* Value returned to the caller */
    int left;  /* Left */
    long next;  /* Result from lseek */
    int status;  /* Result from DbBestFit */

    if (db->space) {
        status = DbBestFit(db->space, &avail, &pos);
        if (status == -1)
            return 0L;
    } else
        status = 0;

    if (status == 1 && *size <= avail) {
        if (*size + sizeof(int) >= avail) {
            *size = avail;
            return DbRemoveBlock(db->space, avail, pos);
        }
        left = avail - *size - sizeof(int);
        next = pos + *size + sizeof(int);
        if (!DbSplitBlock(db, avail, pos, left, next))
            return 0L;
        return pos;
    }
    if ((next = lseek(db->handle, 0L, 2)) == -1L) {
        DbError = 7;
        return 0L;
    }
    return next;
}
