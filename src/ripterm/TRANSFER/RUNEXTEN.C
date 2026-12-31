/* Run extension. */

extern char DataSecurity;
extern long HostBuffer;
extern char UploadList[];
extern long UploadHead;
extern char AppExtension[];
extern char AppTemplate[];
extern char TransferTxtCantOpenApplicati[];
extern char TransferFmtCantReadApplicati[];
extern char TransferTxtFilename[];
extern char TransferFmtRunS[];
extern char AppCommand[];
extern int AppFlags;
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

void far RunExtension(void)
{
    int value, j;
    int temp;
    int temp2;
    char far *cursor;
    long offset;
    char far *cursor2;
    char buf[256];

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
