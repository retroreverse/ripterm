/* Merge directory. */

extern long HostBuffer;
extern char PhoneioTxtR[];
extern char PhoneioFmtMergeDirectorySOrO[];
extern char PhoneioTxtMerge[];
extern char PhoneioTxtOverwrite[];
extern char PhoneioFmtOverwriteFile12S[];
extern int far fclose();
extern long far filelength();
extern long far fopen();
extern int far sprintf();
extern int far strcpy();
extern int far strupr();
extern int far StripDir();
extern int far YesNo();
extern long far Format();
extern int far Question();

int far MergeDirectory(long path)
{
    int result;
    char far *cursor;
    long offset;
    char buf[128];

    strcpy(buf, path);
    StripDir(buf);
    strupr(buf);
    if (!(cursor = (char far *)fopen(path, PhoneioTxtR))) {
        return 1;
    }
    offset = filelength((*(signed char far *)(cursor + 4)));
    if (offset == 10000L) {
        fclose(cursor);
        sprintf(HostBuffer, PhoneioFmtMergeDirectorySOrO, buf);
        result = Question(68, 60, HostBuffer, PhoneioTxtMerge,
            PhoneioTxtOverwrite, 50, 24, 0, 525);
        if (result == (-1)) {
            return 0;
        }
        if (!result) {
            return -1;
        }
        return 1;
    }
    fclose(cursor);
    result = YesNo(75, 50, Format(PhoneioFmtOverwriteFile12S, buf), 1, -1);
    if (result == (-1)) {
        return 0;
    }
    return result;
}
