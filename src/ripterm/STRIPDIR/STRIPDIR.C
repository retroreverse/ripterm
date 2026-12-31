/* File name without drive or path. */

extern char StripDirValue[];
extern int far fnmerge();
extern int far fnsplit();

long far StripDir(long path)
{
    char name[10];
    char suffix[6];

    if (!path) {
        return 0L;
    }
    fnsplit(path, 0L, 0L, name, suffix);
    fnmerge(path, StripDirValue, StripDirValue, name, suffix);
    return path;
}
