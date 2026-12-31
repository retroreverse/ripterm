/* Run extension. */

extern char DataSecurity;  /* Data security shared across routines */
extern long HostBuffer;  /* Host buffer shared across routines */
extern char UploadList[];  /* Upload list shared across routines */
extern long UploadHead;  /* Referenced by RunExtension */
extern char AppExtension[];  /* App extension shared across routines */
extern char AppTemplate[];  /* Shared by EditApps and RunExtension */
extern char TransferTxtCantOpenApplicati[];  /* Display text for RunExtension */
extern char TransferFmtCantReadApplicati[];  /* Format template for RunExtension */
extern char TransferTxtFilename[];  /* Display text for RunExtension */
extern char TransferFmtRunS[];  /* Format template for RunExtension */
extern char AppCommand[];  /* App command shared across routines */
extern int AppFlags;  /* App flags shared across routines */
extern int far close();
extern int far sprintf();
extern long far strchr();
extern int far stricmp();
extern int far ExpandHost();
extern int far SetVar();
extern int far RunProgram();
extern int far ListFree();
extern int far Trim();
extern int far YesNo();
extern int far Message();
extern int far OpenApps();
extern int far ReadApp();

/* Run extension. Uses OpenApps and ListFree. */
void far RunExtension(void)
{
    int value, j;  /* Result from OpenApps */
    int temp;
    int temp2;
    char far *cursor;  /* Current position */
    long offset;  /* Passed to strchr */
    char far *cursor2;  /* Result from strchr */
    char buf[256];  /* Passed to RunProgram */

    value = -1;
    cursor = (*(char far * *)&UploadHead);
    for (; cursor; cursor = (*(char far * far *)cursor)) {
        offset = (*(long far *)(cursor + 8));
        cursor2 = (char far *)strchr(offset, 46);
        if (cursor2) {
            (*(int *)(char *)&cursor2)++;
            j = 0;
            do {
                if ((*(char far *)cursor2) != 0 && !(stricmp((char far
                    *)((char near *)AppExtension + (j * 6)), cursor2)) &&
                    (*(int *)&AppTemplate[j * 6])) {
                    if (value == (-1) && (value = OpenApps()) == (-1)) {
                        Message(-1, TransferTxtCantOpenApplicati);
                    } else {
                        if (!(ReadApp(value, j))) {
                            Message(-1, TransferFmtCantReadApplicati, j);
                        } else {
                            Trim(AppCommand);
                            if ((*(char *)AppCommand) != 0 &&
                                SetVar(TransferTxtFilename, offset)) {
                                temp2 = DataSecurity;
                                DataSecurity = 0;
                                ExpandHost(AppCommand, buf, 256);
                                DataSecurity = (*(char *)(char *)&temp2);
                                if ((*(int *)&AppTemplate[j * 6]) == 1) {
                                    sprintf(HostBuffer, TransferFmtRunS, buf);
                                    temp = YesNo(25, 40, HostBuffer, 0, -1);
                                    if (temp < 1) {
                                        goto resume;
                                    }
                                }
                                RunProgram(buf, AppFlags);
                                break;
                            }
                        }
                    }
                }
            resume:;
                j++;
            } while (j < 10);
        }
    }
    if (value != (-1)) {
        close(value);
    }
    ListFree(UploadList, 1);
}
