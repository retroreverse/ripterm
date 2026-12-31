/* Get options. */

extern char DefaultZoom;  /* Default zoom shared across routines */
extern char DefaultStatus;  /* Default status shared across routines */
extern long HistoryLimit;  /* History limit shared across routines */
extern char Keyboard101;  /* Keyboard 101 shared across routines */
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
extern char GetOptionsCtrl[];  /* Referenced by GetOptions */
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
extern char OptFmtLd[];  /* Format template for GetOptions */
extern char OptTxt0[];  /* Display text for GetOptions */
extern char OptFmtD[];  /* Format template for GetOptions */
extern char DownloadPath[];  /* Shared by GetOptions and PutOptions */
extern char UploadPath[];  /* Shared by GetOptions and PutOptions */
extern char PrinterText[];  /* Printer text shared across routines */
extern char HistoryTextSize[];  /* History text size shared across routines */
extern int far sprintf();
extern int far strcpy();
extern int far LoadModem();

/* Local call target for BCC. The object joiner resolves EndSlash in its own module. */
int far EndSlash() { }

/* Get options. Calls LoadModem and EndSlash. */
void far GetOptions(void)
{
    int i;

    LoadModem();
    EndSlash(DownloadDir);
    EndSlash(UploadDir);
    i = 0;
    do {
        GetOptionsCtrl[i * 56] = 0;
        i++;
    } while (i < 25);
    sprintf(HistoryTextSize, OptFmtLd, (HistoryLimit / 1024L));
    if (PrinterPort == (-1)) {
        strcpy(PrinterText, OptTxt0);
    } else {
        sprintf(PrinterText, OptFmtD, PrinterPort);
    }
    strcpy(DownloadPath, DownloadDir);
    strcpy(UploadPath, UploadDir);
    StatusBox = DefaultStatus;
    ZoomBoxState = DefaultZoom;
    BellBox = (char)(!QuietBell);
    Vt102Box = Vt102;
    SwapBox = SwapMemory;
    FieldSelectBox = (char)(!FieldSelectOff);
    KeyboardBox = Keyboard101;
    HotKeysBox = (char)(!HotKeysOff);
    SecurityBox = DataSecurity;
    RecoveryBox = (char)(!RecoveryOff);
    AutoZBox = (char)(!AutoZOff);
    ForceDtrBox = (char)(!LeaveDtr);
    AlarmBox = (char)(!QuietKeys);
}
