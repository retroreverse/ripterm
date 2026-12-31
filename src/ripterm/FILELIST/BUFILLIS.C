/* Find the next file, descending into subdirectories on request. */

#include <dos.h>
#include <dir.h>
#include <stat.h>

#define AllFiles  MK_FP(_DS, 0xc542)
#define Current   MK_FP(_DS, 0xc546)
#define Parent    MK_FP(_DS, 0xc548)
#define Separator MK_FP(_DS, 0xc54b)

#pragma option -a-
typedef struct {
    struct ffblk entry[10];  /* Entry */
    char far *spec;  /* Spec */
    char dir[128], mask[13];  /* Directory, Bit selection mask */
    int state, depth, recurse;  /* State, Depth, Recurse */
} Search;

typedef struct {
    int (far *next)();  /* Next callback */
    void (far *close)();  /* Close callback */
    Search far *scan;  /* Scan code */
    char name[128];  /* Name string */
} FileList;
#pragma option -a.

extern int far strcat();
extern int far strcmp();
extern int far strcpy();
extern char far * far strrchr();
extern int far FileStamp();
extern char far * far AllocPort();
extern int far FreePort();

/* Local call target for BCC. The object joiner resolves NextFileSpec in its own module. */
int far NextFileSpec() { }

/* Find the next file, descending into subdirectories on request. */
int far BuildFileList(FileList far *file)
{
    Search far *scan;  /* Passed to NextFileSpec */
    char far *path;  /* Result from AllocPort */
    char far *end;  /* Result from strrchr */
    struct stat status;  /* Operation status */
    int found;  /* Found */

    path = 0;
    scan = file->scan;
    path = AllocPort(128);
    if (!path)
        return 0;
    for (;;) {
        switch (scan->state) {
        case 0:
            NextFileSpec(scan);
            if (scan->mask[0] == 0) {
                return 0;
            }
            scan->state = 1;
            continue;
        case 1:
            strcpy(path, scan->dir);
            strcat(path, scan->mask);
            found = !findfirst(path, &scan->entry[scan->depth], 0);
            if (found) {
                strcpy(file->name, scan->dir);
                strcat(file->name, scan->entry[scan->depth].ff_name);
                scan->state = 2;
                FileStamp(file);
                if (path)
                    FreePort(path);
                return 1;
            }
            scan->state = 3;
            continue;
        case 2:
            found = !findnext(&scan->entry[scan->depth]);
            if (found) {
                strcpy(file->name, scan->dir);
                strcat(file->name, scan->entry[scan->depth].ff_name);
                FileStamp(file);
                if (path) {
                    FreePort(path);
                }
                return 1;
            }
            scan->state = 3;
            continue;
        case 3:
            if (scan->depth >= 9 || !scan->recurse) {
                scan->state = 6;
                continue;
            }
            strcpy(path, scan->dir);
            strcat(path, AllFiles);
            found = !findfirst(path, &scan->entry[scan->depth], FA_DIREC);
            if (!found) {
                scan->state = 6;
                continue;
            }
            scan->state = 5;
            continue;
        case 4:
            found = !findnext(&scan->entry[scan->depth]);
            if (!found) {
                scan->state = 6;
                continue;
            }
            scan->state = 5;
            continue;
        case 5:
            strcpy(path, scan->dir);
            strcat(path, scan->entry[scan->depth].ff_name);
            stat(path, &status);
            if (strcmp(scan->entry[scan->depth].ff_name, Current)
                && strcmp(scan->entry[scan->depth].ff_name, Parent)
                && (status.st_mode & S_IFDIR)) {
                strcpy(scan->dir, path);
                strcat(scan->dir, Separator);
                scan->depth++;
                scan->state = 1;
                continue;
            }
            scan->state = 4;
            continue;
        case 6:
            if (!scan->depth) {
                scan->state = 0;
                continue;
            }
            scan->depth--;
            end = strrchr(scan->dir, '\\');
            if (end) {
                *end = 0;
            }
            end = strrchr(scan->dir, '\\');
            if (!end) {
                end = strrchr(scan->dir, ':');
            }
            if (end) {
                end++;
            } else {
                end = scan->dir;
            }
            *end = 0;
            scan->state = 4;
            continue;
        default:
            if (path)
                FreePort(path);
            return 0;
        }
    }
    return 0;
}
