/* Named field lookup. */

extern int far stricmp();

/* Handle field in the record database. Calls stricmp. */
long far DbField(long name, char far *fields)
{
    while (fields && (*(long far *)fields)) {
        if (!(stricmp(name, (*(long far *)fields)))) {
            return (*(long far *)fields);
        }
        (*(int *)(char *)&fields) += 4;
    }
    return 0L;
}
