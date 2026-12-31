/* Test dir. */

extern char CmdlineFmtSS[];
extern char CmdlineTxtTemp[];
extern char CmdlineTxtW[];
extern int far fclose();
extern long far fopen();
extern int far unlink();
extern int far sprintf();

int far TestDir(long path)
{
    long offset;
    char buf[128];

    sprintf(buf, CmdlineFmtSS, path, CmdlineTxtTemp);
    if (!(offset = fopen(buf, CmdlineTxtW))) {
        return 1;
    }
    fclose(offset);
    unlink(buf);
    return 0;
}
