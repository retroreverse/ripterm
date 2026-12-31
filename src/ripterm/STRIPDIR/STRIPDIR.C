/* File name without drive or path. */

extern char StripDirValue[];  /* Referenced by StripDir */
extern int far fnmerge();
extern int far fnsplit();

/* File name without drive or path. Calls fnsplit and fnmerge. */
long far StripDir(long path)
{
    char name[10];  /* Name string */
    char suffix[6];  /* Suffix */

    if (!path) {
        return 0L;
    }
    fnsplit(path, 0L, 0L, name, suffix);
    fnmerge(path, StripDirValue, StripDirValue, name, suffix);
    return path;
}
