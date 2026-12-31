/* Database load. */

extern int DbError;  /* Database error shared across routines */
extern char DbLoadPtr2[];  /* Referenced by DbLoad */
extern char DbLoadValue[];  /* Referenced by DbLoad */
extern long DbLoadPtr;  /* Referenced by DbLoad */
extern long far malloc();
extern int far DbFreeRecord();
extern int far DbReadData();
extern int far DbUnpack();
extern int far DbReadSize();

/* Load database. Return DbLoadPtr2. */
long far DbLoad(int handle, long position, int count)
{
    int length;  /* Result from DbReadData */

    if ((DbReadSize(handle, position, DbLoadValue)) == (-1)) {
        return 0L;
    }
    if (!((*(long *)DbLoadPtr2) = malloc((*(int *)DbLoadValue)))) {
    resume:;
        DbError = 5;
        return 0L;
    }
    if (!(DbLoadPtr = malloc((count + 1) << 2))) {
        DbFreeRecord(DbLoadPtr2);
        goto resume;
    }
    if ((length = DbReadData(handle, position, (*(int *)DbLoadValue), (*(long
        *)DbLoadPtr2))) == (-1)) {
        DbFreeRecord(DbLoadPtr2);
        return 0L;
    }
    DbUnpack((*(long *)DbLoadPtr2), length, DbLoadPtr, count);
    return DbLoadPtr2;
}
