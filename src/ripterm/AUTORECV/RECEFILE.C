/* Process the files received by an automatic transfer. */

#include <dos.h>
#include <string.h>

typedef struct File {
    struct File *next, *prev;
    char *name;
} File;

extern unsigned ReceivedHead, ReceivedHeadSeg;
extern char ReceivedList[], AutorecvTxtRiptermHl2[], AutorecvTxtRip[];
extern void PlayRip(char *, int);
extern char *FindNoCase(char *, char *);
extern void ListFree(void *, int);
extern void setmem(void *, unsigned, char);

void UpdateHelp(char *name) { }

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
