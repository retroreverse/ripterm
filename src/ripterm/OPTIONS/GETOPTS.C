/* Get options. */

extern char DefaultZoom;
extern char DefaultStatus;
extern long HistoryLimit;
extern char Keyboard101;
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
extern char GetOptionsCtrl[];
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
extern char OptFmtLd[];
extern char OptTxt0[];
extern char OptFmtD[];
extern char DownloadPath[];
extern char UploadPath[];
extern char PrinterText[];
extern char HistoryTextSize[];
extern int far sprintf();
extern int far strcpy();
extern int far LoadModem();

int far EndSlash() { }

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
