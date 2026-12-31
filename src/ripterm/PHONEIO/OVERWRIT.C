/* Overwrite. */

extern char PhoneioFmtOverwriteFile8S[];  /* Format template for Overwrite */
extern int far strcpy();
extern int far strupr();
extern int far StripDir();
extern int far FileExists();
extern int far YesNo();
extern long far Format();

/* Determine the overwrite. Uses FileExists and Format. */
int far Overwrite(long path)
{
    int result;  /* Result from YesNo */
    char buf[128];  /* Passed to strcpy */

    if (!(FileExists(path))) {
        return 1;
    }
    strcpy(buf, path);
    StripDir(buf);
    strupr(buf);
    result = YesNo(75, 50, Format(PhoneioFmtOverwriteFile8S, buf), 1, -1);
    if (result == (-1)) {
        return 0;
    }
    return result;
}
