/* Database load. */

extern int DbError;
extern char DbLoadPtr2[];
extern char DbLoadValue[];
extern long DbLoadPtr;
extern long far malloc();
extern int far DbFreeRecord();
extern int far DbReadData();
extern int far DbUnpack();
extern int far DbReadSize();

long far DbLoad(int handle, long position, int count)
{
    int length;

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
