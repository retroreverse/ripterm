/* Default file extension. */

extern int far fnmerge();
extern int far fnsplit();

/* Determine the default ext. Calls fnsplit and fnmerge. */
long far DefaultExt(long path, long ext, long target)
{
    int value;  /* Result from fnsplit */
    char drive[4];  /* Drive */
    char name[10];  /* Name string */
    char suffix[6];  /* Suffix */
    char dir[66];  /* Directory */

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
