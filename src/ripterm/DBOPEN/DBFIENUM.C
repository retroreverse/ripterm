/* Look up a field name in the record layout. */

#include <string.h>

/* Handle field number in the record database. Calls stricmp. */
int far DbFieldNumber(char *name, char **fields, int count)
{
    int i;

    for (i = 0; i < count; i++)
        if (!stricmp(name, *fields++))
            return i;
    return -1;
}
