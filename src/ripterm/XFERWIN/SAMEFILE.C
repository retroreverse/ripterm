/* Look for a filename in the transfer list. */

typedef struct File {
    struct File far *next;
    struct File far *prev;
    char far *name;
} File;

typedef struct {
    char header[8];
    File far *first;
} Transfer;

extern int far stricmp();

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
