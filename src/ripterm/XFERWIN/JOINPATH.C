/* Join path. */

extern char XferwinTxtBlank[];  /* Display text for JoinPath */
extern int far strcat();
extern int far fnmerge();
extern int far fnsplit();

/* Join path. Uses strcat and fnmerge. */
void far JoinPath(long dest, long path, long file)
{
    char drive[4];  /* Drive */
    char name[10];  /* Name string */
    char ext[6];  /* Ext */
    char pathBuf[128];  /* Passed to fnmerge */
    char dir[66];  /* Directory */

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
