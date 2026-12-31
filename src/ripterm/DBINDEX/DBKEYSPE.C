/* Assemble the key description from a list of fields. */

extern char DbspaceFlag;
extern int DbError;
extern int DbFieldOffset(char *, char **, int, char *);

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
