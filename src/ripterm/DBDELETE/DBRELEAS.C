/* Database release. */

extern int far DbFree();

/* Release database. Calls DbFree. */
int far DbRelease(long db, long record, int field)
{
    if ((DbFree(db, record, field)) != 1) {
        return -1;
    }
    return 1;
}
