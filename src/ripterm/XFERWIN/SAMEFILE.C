/* Look for a filename in the transfer list. */

typedef struct File {
    struct File far *next;  /* Link to the next entry */
    struct File far *prev;  /* Link to the preceding entry */
    char far *name;  /* Name string */
} File;

typedef struct {
    char header[8];  /* Header */
    File far *first;  /* First */
} Transfer;

extern int far stricmp();

/* Look for a filename in the transfer list. Calls stricmp. */
int far SameFile(Transfer far *list, char far *name)
{
    File far *file;

    if (list && list->first) {
        for (file = list->first; file; file = file->next)
            if (!stricmp(file->name, name))
                return 1;
    }
    return 0;
}
