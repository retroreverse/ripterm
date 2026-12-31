/* Unlink a closed index file and release its header. */

#include <dos.h>

typedef struct File {
    char header[26];  /* Header */
    struct File far *next;  /* Link to the next entry */
} File;

extern unsigned IxFiles, IxFilesSeg;  /* Used together in IxFreeFile */
extern void far farfree();
extern int far IxValidFile();

/* Handle free file in the index tree. Calls IxValidFile. */
int far IxFreeFile(File far *file)
{
    File far *prev;

    if (!IxValidFile(file))
        return -1;
    if (MK_FP(IxFilesSeg, IxFiles) == file) {
        _AX = FP_SEG(file->next);
        _DX = FP_OFF(file->next);
        IxFilesSeg = _AX;
        IxFiles = _DX;
    } else {
        for (prev = MK_FP(IxFilesSeg, IxFiles); prev; prev = prev->next)
            if (prev->next && prev->next == file) {
                prev->next = file->next;
                break;
            }
    }
    farfree(file);
    return 1;
}
