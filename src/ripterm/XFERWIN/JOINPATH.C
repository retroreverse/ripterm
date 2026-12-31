/* Join path. */

extern char XferwinTxtBlank[];
extern int far strcat();
extern int far fnmerge();
extern int far fnsplit();

void far JoinPath(long dest, long path, long file)
{
    char drive[4];
    char name[10];
    char ext[6];
    char pathBuf[128];
    char dir[66];

    strcat(file, XferwinTxtBlank);
    if ((fnsplit(dest, 0L, 0L, 0L, 0L)) & 24) {
        strcat(file, dest);
        return;
    }
    fnsplit(dest, 0L, 0L, name, ext);
    fnsplit(path, drive, dir, 0L, 0L);
    fnmerge(pathBuf, drive, dir, name, ext);
    strcat(file, pathBuf);
}
