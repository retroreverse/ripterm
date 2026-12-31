/* Process the files received by an automatic transfer. */

#include <dos.h>
#include <string.h>

typedef struct File {
    struct File *next, *prev;  /* Link to the next entry, Link to the preceding entry */
    char *name;  /* Name string */
} File;

extern unsigned ReceivedHead, ReceivedHeadSeg;  /* Used together in ReceivedFile */
extern char ReceivedList[], AutorecvTxtRiptermHl2[], AutorecvTxtRip[];  /* Used together in ReceivedFile */
extern void PlayRip(char *, int);
extern char *FindNoCase(char *, char *);
extern void ListFree(void *, int);
extern void setmem(void *, unsigned, char);

/* Local call target for BCC. The object joiner resolves UpdateHelp in its own module. */
void UpdateHelp(char *name) { }

/* Process the files received by an automatic transfer. Uses PlayRip and ListFree. */
void ReceivedFile(int action)
{
    File *file;

    for (file = MK_FP(ReceivedHeadSeg, ReceivedHead);
         file; file = file->next) {
        switch (action) {
        case 0:
            PlayRip(file->name, 1);
            break;
        case 3:
            UpdateHelp(file->name);
            break;
        case 4:
            if (!stricmp(file->name, AutorecvTxtRiptermHl2))
                UpdateHelp(file->name);
            break;
        case 5:
            if (FindNoCase(file->name, AutorecvTxtRiptermHl2))
                UpdateHelp(file->name);
            else if (FindNoCase(file->name, AutorecvTxtRip))
                PlayRip(file->name, 1);
            break;
        }
    }
    if (MK_FP(ReceivedHeadSeg, ReceivedHead)) {
        ListFree(ReceivedList, 1);
        setmem(ReceivedList, 16, 0);
    }
}
