/* Default file extension. */

extern int far fnmerge();
extern int far fnsplit();

long far DefaultExt(long path, long ext, long target)
{
    int value;
    char drive[4];
    char name[10];
    char suffix[6];
    char dir[66];

    if (!path || !target) {
        return 0L;
    }
    value = fnsplit(path, drive, dir, name, suffix);
    if (value & 2) {
        if (!(value & 8) && !(value & 16)) {
            fnmerge(path, drive, ext, name, suffix);
        }
    } else {
        if (value & 8 || value & 16) {
            fnmerge(path, drive, dir, name, target);
        } else {
            fnmerge(path, drive, ext, name, target);
        }
    }
    return path;
}
