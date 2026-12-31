/* Assemble the key description from a list of fields. */

extern char DbspaceFlag;  /* Shared by DbKeySpec and DbReadSpec */
extern int DbError;  /* Database error shared across routines */
extern int DbFieldOffset(char *, char **, int, char *);

/* Handle key spec in the record database. Calls DbFieldOffset. */
int DbKeySpec(char *first, char **fields, char *key, int size)
{
    char *p = key;

    *p++ = DbspaceFlag;
    if (DbFieldOffset(key, &p, size, first) == -1) {
        DbError = 11;
        return -1;
    }
    if (fields)
        while (*fields)
            if (DbFieldOffset(key, &p, size, *fields++) == -1) {
                DbError = 11;
                return -1;
            }
    return p - key;
}
