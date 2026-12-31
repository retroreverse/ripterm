/* Temporary file sequence. */

extern int TempNumber;  /* Referenced by TempName */
extern char TmpnameFmtTmp05U[];  /* Format template for TempName */
extern char TempPath[];  /* Referenced by TempName */
extern int far sprintf();

/* Temp name. Return TempPath. */
long far TempName(void)
{
    sprintf(TempPath, TmpnameFmtTmp05U, TempNumber++);
    return TempPath;
}
