/* Put options. */

extern char far *Setup;
extern int DefaultZoom;
extern int DefaultStatus;
extern long HistoryLimit;
extern int Keyboard101;
extern char QuietBell;
extern char DataSecurity;
extern char Vt102;
extern char HotKeysOff;
extern char RecoveryOff;
extern char SwapMemory;
extern char AutoZOff;
extern char FieldSelectOff;
extern char DownloadDir[];
extern char UploadDir[];
extern int PrinterPort;
extern char LeaveDtr;
extern char QuietKeys;
extern int StatusVisible;
extern char StatusBox;
extern char ZoomBoxState;
extern char BellBox;
extern char Vt102Box;
extern char SwapBox;
extern char FieldSelectBox;
extern char KeyboardBox;
extern char HotKeysBox;
extern char SecurityBox;
extern char RecoveryBox;
extern char AutoZBox;
extern char ForceDtrBox;
extern char AlarmBox;
extern int ZoomEnabled;
extern char DownloadPath[];
extern char UploadPath[];
extern char PrinterText[];
extern char HistoryTextSize[];
extern long far atol();
extern int far strcpy();
extern int far SetShift();
extern int far ClearShift();

int far EndSlash() { }

void far PutOptions(void)
{
    int printer;

    HistoryLimit = ((atol(HistoryTextSize)) << 10);
    DefaultStatus = StatusBox;
    DefaultZoom = ZoomBoxState;
    QuietBell = (char)(!BellBox);
    Vt102 = Vt102Box;
    SwapMemory = SwapBox;
    FieldSelectOff = (char)(!FieldSelectBox);
    Keyboard101 = KeyboardBox;
    HotKeysOff = (char)(!HotKeysBox);
    DataSecurity = SecurityBox;
    RecoveryOff = (char)(!RecoveryBox);
    AutoZOff = (char)(!AutoZBox);
    LeaveDtr = (char)(!ForceDtrBox);
    QuietKeys = (char)(!AlarmBox);
    StatusVisible = DefaultStatus;
    ZoomEnabled = DefaultZoom;
    strcpy(DownloadDir, DownloadPath);
    strcpy(UploadDir, UploadPath);
    EndSlash(DownloadDir);
    EndSlash(UploadDir);
    printer = atol(PrinterText);
    if (!printer) {
        PrinterPort = -1;
    } else {
        PrinterPort = printer;
    }
    if (HotKeysOff != 0) {
        (*(int far *)(Setup + 20)) = 0;
        ClearShift(16);
    } else {
        (*(int far *)(Setup + 20)) = 1;
        SetShift(16);
    }
    (*(int far *)(Setup + 8)) = DefaultStatus;
}
