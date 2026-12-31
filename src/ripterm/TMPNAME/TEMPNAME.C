/* Temporary file sequence. */

extern int TempNumber;
extern char TmpnameFmtTmp05U[];
extern char TempPath[];
extern int far sprintf();

long far TempName(void)
{
    sprintf(TempPath, TmpnameFmtTmp05U, TempNumber++);
    return TempPath;
}
