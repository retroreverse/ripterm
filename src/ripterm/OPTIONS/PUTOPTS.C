/* Put options. */

extern char far *Setup;  /* Setup shared across routines */
extern int DefaultZoom;  /* Default zoom shared across routines */
extern int DefaultStatus;  /* Default status shared across routines */
extern long HistoryLimit;  /* History limit shared across routines */
extern int Keyboard101;  /* Keyboard 101 shared across routines */
extern char QuietBell;  /* Quiet bell shared across routines */
extern char DataSecurity;  /* Data security shared across routines */
extern char Vt102;  /* VT 102 shared across routines */
extern char HotKeysOff;  /* Hot keys off shared across routines */
extern char RecoveryOff;  /* Recovery off shared across routines */
extern char SwapMemory;  /* Swap memory shared across routines */
extern char AutoZOff;  /* Auto z off shared across routines */
extern char FieldSelectOff;  /* Field select off shared across routines */
extern char DownloadDir[];  /* Download directory shared across routines */
extern char UploadDir[];  /* Upload directory shared across routines */
extern int PrinterPort;  /* Printer port shared across routines */
extern char LeaveDtr;  /* Leave DTR shared across routines */
extern char QuietKeys;  /* Quiet keys shared across routines */
extern int StatusVisible;  /* Status visible shared across routines */
extern char StatusBox;  /* Shared by GetOptions and PutOptions */
extern char ZoomBoxState;  /* Shared by GetOptions and PutOptions */
extern char BellBox;  /* Shared by GetOptions and PutOptions */
extern char Vt102Box;  /* Shared by GetOptions and PutOptions */
extern char SwapBox;  /* Shared by GetOptions and PutOptions */
extern char FieldSelectBox;  /* Shared by GetOptions and PutOptions */
extern char KeyboardBox;  /* Shared by GetOptions and PutOptions */
extern char HotKeysBox;  /* Shared by GetOptions and PutOptions */
extern char SecurityBox;  /* Shared by GetOptions and PutOptions */
extern char RecoveryBox;  /* Shared by GetOptions and PutOptions */
extern char AutoZBox;  /* Shared by GetOptions and PutOptions */
extern char ForceDtrBox;  /* Shared by GetOptions and PutOptions */
extern char AlarmBox;  /* Shared by GetOptions and PutOptions */
extern int ZoomEnabled;  /* Zoom enabled shared across routines */
extern char DownloadPath[];  /* Shared by GetOptions and PutOptions */
extern char UploadPath[];  /* Shared by GetOptions and PutOptions */
extern char PrinterText[];  /* Printer text shared across routines */
extern char HistoryTextSize[];  /* History text size shared across routines */
extern long far atol();
extern int far strcpy();
extern int far SetShift();
extern int far ClearShift();

/* Local call target for BCC. The object joiner resolves EndSlash in its own module. */
int far EndSlash() { }

/* Put options. Uses EndSlash and SetShift. */
void far PutOptions(void)
{
    int printer;  /* Result from atol */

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
