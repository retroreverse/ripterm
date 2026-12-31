/* Store the key description in the new index. */

#include <alloc.h>
#include <string.h>

extern char far *DbinitPhysicalIndexPtr;  /* Dbinit physical index pointer shared across routines */
extern int DbError;  /* Database error shared across routines */
extern int far DbKeySpec();
extern int far IxAdd();

/* Store the key description in the new index. Calls DbKeySpec and IxAdd. */
int far DbIndexHeader(long index)
{
    int size, length;  /* Result from strlen, Result from DbKeySpec */
    char far *header;  /* Result from malloc */

    size = strlen(DbinitPhysicalIndexPtr) + 2;
    if (!(header = malloc(size))) {
        DbError = 5;
        return -1;
    }
    length = DbKeySpec(DbinitPhysicalIndexPtr, 0L, header, size);
    if (IxAdd(index, header, length, 0L, 0) != 1) {
        farfree(header);
        DbError = 9;
        return -1;
    }
    farfree(header);
    return 1;
}
