/* Test dir. */

extern char CmdlineFmtSS[];  /* Format template for TestDir */
extern char CmdlineTxtTemp[];  /* Display text for TestDir */
extern char CmdlineTxtW[];  /* Display text for TestDir */
extern int far fclose();
extern long far fopen();
extern int far unlink();
extern int far sprintf();

/* Test directory. Uses sprintf and unlink. */
int far TestDir(long path)
{
    long offset;  /* Result from fopen */
    char buf[128];  /* Passed to sprintf */

    sprintf(buf, CmdlineFmtSS, path, CmdlineTxtTemp);
    if (!(offset = fopen(buf, CmdlineTxtW))) {
        return 1;
    }
    fclose(offset);
    unlink(buf);
    return 0;
}
