/* Session state and terminal defaults. */

#include "RIPTYPES.H"

char ButtonTextBuf[141];  /* Button text buffer */
int ButtonText;  /* Used by SaveButtonText and SelectGroup */
int MaxColor;  /* Shared by InitPen and StartGraphics */
int ScreenColors;  /* Referenced by StartGraphics */
int MenuHeight;  /* Used by DropMenu and HiliteItem */
int MenuCharWidth;  /* Used by PullDown and CountLines */
int KeyCode;  /* Used by Dial and MoveFont */
int KeyScan;  /* Used by MacroDialog and PhoneBook */
int CurrentChoice;  /* Used by DrawButton and PaintIconButton */
int ShiftState;  /* Used by ShowHelp and EditEntry */
int CrtStatus;                              /* EGA input status port */
char DialSeconds[35];  /* Shared by Dial and DialDefaults */
int EscapeIndex;  /* Shared by DoEscape and ReadEscape */
int EscapeLen;  /* Used by DoEscape and EndEscape */
char AnsiDefaults[20];  /* Referenced by ResetAnsi */
int AnsiSeg;  /* ANSI seg */
int AnsiState;  /* Used by BrightInk and DecodeAttr */
char AnsiSave[18];  /* Referenced by DoEscape */
char SavedPalette[32];  /* Used by LoadPalette and RipCommand */
char far *XferArea;  /* Transfer area */
int XferWindow;  /* Used by AutoZmodem and Download */
char GlyphBits[124];  /* Referenced by MakeGlyph */
char GlyphHeightHi;  /* Referenced by FontMetrics */
char GlyphBottom;  /* Referenced by FontMetrics */
char GlyphWidthHi;  /* Referenced by FontMetrics */
char GlyphImage;  /* Shared by FontMetrics and MakeGlyph */
int MakeGlyphValue;  /* Make glyph value */
int MakeGlyphValue2;  /* Referenced by MakeGlyph */
int GlyphSize;  /* Referenced by FontMetrics */
int GlyphWidth;  /* Shared by FontMetrics and MakeGlyph */
int GlyphHeight;  /* Shared by FontMetrics and MakeGlyph */
int FontOffset;  /* Shared by FontMetrics and MakeGlyph */
char ClearEntryBuf[20];  /* Referenced by ClearEntry */
char far *DialPtr;  /* Referenced by Dial */
int DialValue;  /* Dial value */
int DialValue2;  /* Referenced by Dial */
char SystemPath[13];  /* Used by Dial and SystemDir */
char ClearEntryFlag;  /* Referenced by ClearEntry */
char ClearEntryFlag2;  /* Referenced by ClearEntry */
char ClearEntryFlag3;  /* Referenced by ClearEntry */
int OpenDirectoryValue;  /* Referenced by OpenDirectory */
int DialValue3;  /* Shared by ClearEntry and OpenDirectory */
int DialValue4;  /* Shared by ClearEntry and OpenDirectory */
char DialPhone[25];  /* Referenced by ManualDial */
char PhoneEntry[25];  /* Used by ClearEntry and Dial */
char far *ListingFile;  /* Used by CloseListing and ListingChar */
char far *SavedBaud;  /* Shared by ResetPortMode and SetPortMode */
char SavedParity;  /* Shared by ResetPortMode and SetPortMode */
int SavedBits;  /* Shared by ResetPortMode and SetPortMode */
int SavedStops;  /* Shared by ResetPortMode and SetPortMode */
int SavedMode;  /* Shared by ResetPortMode and SetPortMode */
int SavedFlags;  /* Shared by ResetPortMode and SetPortMode */
int SavedMask;  /* Shared by ResetPortMode and SetPortMode */
char LogName[9];  /* Shared by Capture and StatusText */
int AsciiLineHi;  /* ASCII line hi */
int AsciiLine;  /* Shared by SendAsciiFile and LineNumber */
int Protocol;  /* Shared by ReceiveName and SendName */
char TabStops[100];                         /* one flag per column */
char VarFlag;  /* Shared by ExpandVar and Terminal */
char SavedLocks;  /* Shared by Quit and InitTerminal */
char PaperBright;  /* Referenced by DecodeAttr */
char PaperRed;  /* Referenced by DecodeAttr */
char PaperGreen;  /* Referenced by DecodeAttr */
char PaperBlue;  /* Referenced by DecodeAttr */
char InkBright;  /* Referenced by DecodeAttr */
char InkRed;  /* Referenced by DecodeAttr */
char InkGreen;  /* Referenced by DecodeAttr */
char InkBlue;  /* Referenced by DecodeAttr */
char GlyphAttr;  /* Referenced by DecodeAttr */
char AppFlags[20];  /* Used by InitAppButtons and ReadAppButtons */
int AppMode;  /* Used by EditApps and InitAppButtons */
char far *AppData;  /* Shared by EditApps and InitTerminal */
char AppCommand[71];  /* Used by EditApps and RunAppMenu */
char AppRecord[31];  /* Used by CreateApps and EditApps */
char SavedCell[128];  /* Shared by HideCaret and PaintCaret */
int ClickX;  /* Referenced by MouseAction */
int ClickY;  /* Referenced by MouseAction */
int HitField;  /* Referenced by MouseAction */
int MenuNumber;  /* Referenced by MouseAction */
int MenuChoice;  /* Referenced by MouseAction */
int ButtonMask;  /* Referenced by MouseAction */
int MovedataValue;  /* Used by MoveFonts and MoveFont */
int MovedataValue2;  /* Referenced by MoveIcons */
int MovedataValue3;  /* Shared by MoveIcons and MoveIcon */
int MoveFontValue;  /* Move font value */
int MovedataValue4;  /* Shared by MoveFonts and MoveFont */
char IconName[128];  /* Shared by FindIcon and IconPath */
char ReadPcxBuf[62];  /* Referenced by ReadPcx */
char PcxPlanes;  /* Used by DecodePcx and PaintPcx */
char PcxPalette[49];  /* Referenced by PaintPcx */
char ReadPcxBuf2[6];  /* Referenced by ReadPcx */
int ReadPcxValue;  /* Referenced by ReadPcx */
int ReadPcxValue2;  /* Referenced by ReadPcx */
int ReadPcxValue3;  /* Referenced by ReadPcx */
char far *PcxBuffer;  /* Referenced by ReadPcx */
int ReadPcxValue4;  /* Referenced by ReadPcx */
int PcxHeight;  /* Used by DecodePcx and PaintPcx */
int PcxStride;  /* Used by DecodePcx and PaintPcx */
int EditPort;  /* Used by ApplyModem and EditModem */
int EditBaudHi;  /* Shared by EditModem and GetModem */
int EditBaud;  /* Used by ApplyModem and EditModem */
char EditBits;  /* Used by ApplyModem and EditModem */
char EditStops;  /* Used by ApplyModem and EditModem */
char EditParity;  /* Used by ApplyModem and EditModem */
char PhoneEdFlag;  /* Used by EditEntry and GetEntry */
char PhoneEdFlag2;  /* Used by EditEntry and GetEntry */
extern void far ToggleStatus();
extern void far SendAscii();
extern void far KeyUp();
extern void far KeyDown();
extern void far KeyLeft();
extern void far KeyRight();
extern void far KeyHome();
extern void far KeyEnd();
extern void far KeyIns();
extern void far KeyDel();
extern void far KeyPgUp();
extern void far KeyPgDn();
extern void far KeyEscP();
extern void far KeyEscQ();
extern void far KeyEscR();
extern void far KeyEscS();
extern void far KeyEscT();
extern void far KeyEscU();
extern void far KeyMenu();
extern void far KeyUpload();
extern void far KeyDownload();
extern void far KeyEscL();
extern void far DosShell();
extern char ButtonImagePart2[];  /* Button image part 2 */
extern char ButtonImagePart4[];  /* Button image part 4 */
extern char ButtonImagePart5[];  /* Referenced by MarkRange */
extern char ButtonImagePart7[];  /* Button image part 7 */
extern char far *TermAboutRiptermAltF5Ptr;  /* Term about ripterm alt f5 pointer */
extern char far *TermStatusLineAltSpacePtr;  /* Term status line alt space pointer */
extern char far *TermDialingDirectoryAlPtr;  /* Term dialing directory al pointer */
extern char far *TermDownloadFilePgdnPtr;  /* Term download file pgdn pointer */
extern char far *TermCreateVariableAltFPtr;  /* Term create variable alt f pointer */
extern char far *TermModemSettingsAltOPtr;  /* Term modem settings alt o pointer */
extern char far *TermEditApplicationsCtPtr;  /* Term edit applications ct pointer */
extern char WindowLabel15[7];  /* Window label 15 */
extern unsigned char WindowLabel16;  /* Window label 16 */
extern char SpecHome[2];  /* Spec home */
extern char SpecEraseEol[2];  /* Spec erase end of line */
extern char SpecEraseView[2];  /* Spec erase view */
extern char SpecEraseText[2];  /* Spec erase text */
extern int SpecColor;  /* Spec color */
extern char SpecEnd[2];  /* Spec end */
extern char SpecBorder[4];  /* Spec border */
extern char SpecMove[6];  /* Spec move */
extern char SpecGoto[6];  /* Spec goto */
extern char SpecText[4];  /* Spec text */
extern char SpecFontStyle[12];  /* Spec font style */
extern char SpecTextStyle[10];  /* Spec text style */
extern char SpecWindow[14];  /* Spec window */
extern char SpecViewport[10];  /* Spec viewport */
extern char SpecLine[10];  /* Spec line */
extern char SpecRectangle[10];  /* Spec rectangle */
extern char SpecCircle[8];  /* Spec circle */
extern char SpecArc[12];  /* Spec ARC */
extern char SpecOval[14];  /* Spec oval */
extern char SpecPolygon[11];  /* Spec polygon */
extern char SpecBar[10];  /* Spec bar */
extern char SpecFlood[8];  /* Spec flood */
extern char SpecWriteMode[4];  /* Spec write mode */
extern char SpecEllipse[10];  /* Spec ellipse */
extern char SpecFill[6];  /* Spec fill */
extern char SpecFillPattern[20];  /* Spec fill pattern */
extern char SpecFilledPolygon[11];  /* Spec filled polygon */
extern char SpecLineStyle[8];  /* Spec line style */
extern char SpecDraw[14];  /* Spec draw */
extern char SpecPixel[6];  /* Spec pixel */
extern char SpecPalette[34];  /* Spec palette */
extern char SpecTextAt[8];  /* Spec text at */
extern char SpecArcBox[17];  /* Spec ARC box */
extern char SpecOvalBox[11];  /* Spec oval box */
extern char SpecIcon[17];  /* Spec icon */
extern char SpecMouse[23];  /* Spec mouse */
extern char SpecRegion[14];  /* Spec region */
extern char SpecScroll[7];  /* Spec scroll */
extern char SpecCopy[13];  /* Spec copy */
extern char SpecPaste[11];  /* Spec paste */
extern char SpecWriteIcon[7];  /* Spec write icon */
extern char SpecKillFields[3];  /* Spec kill fields */
extern char SpecBeginText[15];  /* Spec begin text */
extern char SpecEndText[3];  /* Spec end text */
extern char SpecRegionText[7];  /* Spec region text */
extern char SpecReset[2];  /* Spec reset */
extern char SpecNoOp[2];  /* Spec no op */
extern char SpecButtonStyle[37];  /* Spec button style */
extern char SpecBezier[20];  /* Spec bezier */
extern char SpecOvalArc[14];  /* Spec oval ARC */
extern char SpecPie[12];  /* Spec pie */
extern char SpecEllipsePie[14];  /* Spec ellipse pie */
extern char SpecButton[19];  /* Spec button */
extern char SpecDefine[9];  /* Spec define */
extern char SpecQuery[9];  /* Spec query */
extern char SpecGraphics[15];  /* Spec graphics */
extern char SpecReadScene[13];  /* Spec read scene */
extern char SpecFileQuery[9];  /* Spec file query */
extern char SpecPaletteSlot[6];  /* Spec palette slot */
extern char SpecTransfer[13];  /* Spec transfer */
extern char SpecHostTransfer[13];  /* Spec host transfer */
extern char SpecPolyline[11];  /* Spec polyline */
extern char TermTxtPromptRiptermPG[23];  /* Display text for prompt ripterm pg */
extern char TermTxtAboutRiptermAltF5[23];  /* Display text for about ripterm alt f5 */
extern char TermTxtSystemInfoAltF10[23];  /* Display text for system info alt f10 */
extern char TermTxtHelpSystemF1[23];  /* Display text for help system f1 */
extern char TermTxtHelpOnMenusCtrlF1[23];  /* Display text for help on menus ctrl f1 */
extern char TermTxtOpenLogFileAltL[23];  /* Display text for open log file alt l */
extern char TermTxtJumpDosAltJ[23];  /* Display text for jump DOS alt j */
extern char MenuLabel86[21];  /* Menu label 86 */
extern char TermTxtX[2];  /* Display text for x */
extern char TermTxtStatusLineAltSpace[30];  /* Display text for status line alt space */
extern char TermTxtButtonHotKeysScrol[30];  /* Display text for button hot keys scrol */
extern char TermTxtDoorwayModeAlt[30];  /* Display text for doorway mode alt */
extern char TermTxtPrinterLogAltP[30];  /* Display text for printer log alt p */
extern char TermTxtClearGraphicsWindo[30];  /* Display text for clear graphics windo */
extern char TermTxtClearTextWindowAlt[30];  /* Display text for clear text window alt */
extern char TermTxtResetAllWindowsAlt[30];  /* Display text for reset all windows alt */
extern char TermTxtViewScrollbackAltB[30];  /* Display text for view scrollback alt b */
extern char TermTxtKeystrokeMacrosAlt[30];  /* Display text for keystroke macros alt */
extern char TermTxtSystemFontAltN[30];  /* Display text for system font alt n */
extern char TermTxtDialingDirectoryAl[26];  /* Display text for dialing directory al */
extern char MenuLabel99[24];  /* Menu label 99 */
extern char TermTxtM[2];  /* Display text for m */
extern char TermTxtHangupModemAltH[26];  /* Display text for hangup modem alt h */
extern char TermTxtInitializeModemAlt[26];  /* Display text for initialize modem alt */
extern char TermTxtModemAutoAnswerAlt[26];  /* Display text for modem auto answer alt */
extern char TermTxtSerialInterruptsAl[26];  /* Display text for serial interrupts al */
extern char TermTxtSerialAddressesAlt[26];  /* Display text for serial addresses alt */
extern char TermTxtDownloadFilePgdn[26];  /* Display text for download file pgdn */
extern char TermTxtUploadFilePgup[26];  /* Display text for upload file pgup */
extern char TermTxtAsciiSettingsAltF7[26];  /* Display text for ASCII settings alt f7 */
extern char TermTxtCreateVariableAltF[29];  /* Display text for create variable alt f */
extern char TermTxtShowVariablesCtrlF[29];  /* Display text for show variables ctrl f */
extern char TermTxtBuiltVariablesCtrl[29];  /* Display text for built variables ctrl */
extern char TermTxtModemSettingsAltO[27];  /* Display text for modem settings alt o */
extern char TermTxtGeneralSettingsAlt[27];  /* Display text for general settings alt */
extern char TermTxtModemPrefixesAltU[27];  /* Display text for modem prefixes alt u */
extern char TermTxtSaveSetupAltS[27];  /* Display text for save setup alt s */
extern char TermTxtEditApplicationsCt[28];  /* Display text for edit applications ct */
extern char TermTxtRunApplicationAltC[28];  /* Display text for run application alt c */
extern char TermTxtProject[10];  /* Display text for project */
extern char TermTxtOptions[10];  /* Display text for options */
extern char TermTxtModem[8];  /* Display text for modem */
extern char TermTxtTransfer[11];  /* Display text for transfer */
extern char TermTxtData[7];  /* Display text for data */
extern char TermTxtSetup[8];  /* Display text for setup */
extern char TermTxtExternal[11];  /* Display text for external */
extern char TermTxtEdit[9];  /* Display text for edit */
extern char TermTxtKill[9];  /* Display text for kill */
extern char TermTxtSaveas[9];  /* Display text for saveas */
extern char TermTxtLoad[9];  /* Display text for load */
extern char TermTxtFind[9];  /* Display text for find */
extern char TermTxtPrint[9];  /* Display text for print */
extern char TermTxtDial[9];  /* Display text for dial */
extern char TermTxtCancel[9];  /* Display text for cancel */
extern char TermTxtMark[9];  /* Display text for mark */
extern char TermTxtUnmark[9];  /* Display text for unmark */
extern char TermTxtToggle[9];  /* Display text for toggle */
extern char TermTxtHelp[9];  /* Display text for help */
extern char TermTxtDialingDirectoryXx[35];  /* Display text for dialing directory xx */
extern char TermTxtAsciiText[15];  /* Display text for ASCII text */
extern char TermTxtXmodem[11];  /* Display text for xmodem */
extern char TermTxtXmodemCrc[15];  /* Display text for xmodem CRC */
extern char TermTxtXmodem1K[14];  /* Display text for xmodem1 k */
extern char TermTxtXmodem1KG[18];  /* Display text for xmodem1 kg */
extern char TermTxtYmodemBatch[21];  /* Display text for ymodem batch */
extern char TermTxtYmodemG[15];  /* Display text for ymodem g */
extern char TermTxtZmodem[11];  /* Display text for ZMODEM */
extern char TermTxtKermit[11];  /* Display text for kermit */
extern char TermTxtExit[12];  /* Display text for exit */
extern char TermTxtAsciiText2[11];  /* Display text for ASCII text 2 */
extern char TermTxtXModemChecksum[19];  /* Display text for x modem checksum */
extern char TermTxtXmodemCrc2[11];  /* Display text for xmodem CRC 2 */
extern char TermTxtXModem1K2[11];  /* Display text for x modem1 k2 */
extern char TermTxtXModem1KG2[15];  /* Display text for x modem1 kg2 */
extern char TermTxtYModem[8];  /* Display text for y modem */
extern char TermTxtYModemG2[12];  /* Display text for y modem g2 */
extern char TermTxtZModem2[8];  /* Display text for z modem 2 */
extern char TermTxtKermit2[7];  /* Display text for kermit 2 */
extern unsigned char MenuLabel157;  /* Menu label 157 */
extern char TermTxtDow[4];  /* Display text for dow */
extern char TermTxtAlarm[6];  /* Display text for alarm */
extern char TermTxtAmpm[5];  /* Display text for ampm */
extern char TermTxtApp0[5];  /* Display text for app 0 */
extern char TermTxtApp1[5];  /* Display text for app 1 */
extern char TermTxtApp2[5];  /* Display text for app 2 */
extern char TermTxtApp3[5];  /* Display text for app 3 */
extern char TermTxtApp4[5];  /* Display text for app 4 */
extern char TermTxtApp5[5];  /* Display text for app 5 */
extern char TermTxtApp6[5];  /* Display text for app 6 */
extern char TermTxtApp7[5];  /* Display text for app 7 */
extern char TermTxtApp8[5];  /* Display text for app 8 */
extern char TermTxtApp9[5];  /* Display text for app 9 */
extern char TermTxtBeep[5];  /* Display text for beep */
extern char TermTxtBlip[5];  /* Display text for blip */
extern char TermTxtCoff[5];  /* Display text for coff */
extern char TermTxtCon[4];  /* Display text for con */
extern char TermTxtCursor[7];  /* Display text for cursor */
extern char TermTxtCurx[5];  /* Display text for curx */
extern char MenuLabel177[3];  /* Menu label 177 */
extern char TermTxtY[2];  /* Display text for y */
extern char TermTxtDate[5];  /* Display text for date */
extern char MenuLabel180[4];  /* Menu label 180 */
extern char TermTxtTime[5];  /* Display text for time */
extern char TermTxtDay[4];  /* Display text for day */
extern char TermTxtDoy[4];  /* Display text for doy */
extern char TermTxtDtw[4];  /* Display text for dtw */
extern char TermTxtDwayoff[8];  /* Display text for dwayoff */
extern char TermTxtDwayon[7];  /* Display text for dwayon */
extern char TermTxtEgw[4];  /* Display text for egw */
extern char TermTxtEtw[4];  /* Display text for etw */
extern unsigned char MenuLabel189;  /* Menu label 189 */
extern char TermTxtYear[5];  /* Display text for year */
extern char TermTxtHkeyoff[8];  /* Display text for hkeyoff */
extern char TermTxtHkeyon[7];  /* Display text for hkeyon */
extern char TermTxtHour[5];  /* Display text for hour */
extern char TermTxtMhour[6];  /* Display text for mhour */
extern char TermTxtMin[4];  /* Display text for minimum */
extern char TermTxtMkill[6];  /* Display text for mkill */
extern char TermTxtMonth[6];  /* Display text for month */
extern char TermTxtMonthnum[9];  /* Display text for monthnum */
extern char TermTxtMstat[6];  /* Display text for mstat */
extern char TermTxtMusic[6];  /* Display text for music */
extern char TermTxtPcb[4];  /* Display text for pcb */
extern char TermTxtRcb[4];  /* Display text for rcb */
extern char TermTxtPhaser[7];  /* Display text for phaser */
extern char TermTxtReset[6];  /* Display text for reset */
extern char TermTxtRestore[8];  /* Display text for restore */
extern char TermTxtRestore0[9];  /* Display text for restore 0 */
extern char TermTxtRestore1[9];  /* Display text for restore 1 */
extern char TermTxtRestore2[9];  /* Display text for restore 2 */
extern char TermTxtRestore3[9];  /* Display text for restore 3 */
extern char TermTxtRestore4[9];  /* Display text for restore 4 */
extern char TermTxtRestore5[9];  /* Display text for restore 5 */
extern char TermTxtRestore6[9];  /* Display text for restore 6 */
extern char TermTxtRestore7[9];  /* Display text for restore 7 */
extern char TermTxtRestore8[9];  /* Display text for restore 8 */
extern char TermTxtRestore9[9];  /* Display text for restore 9 */
extern char TermTxtRestoreall[11];  /* Display text for restoreall */
extern char TermTxtRevphaser[10];  /* Display text for revphaser */
extern char TermTxtRipver[7];  /* Display text for ripver */
extern char TermTxtRmf[4];  /* Display text for rmf */
extern char TermTxtRtw[4];  /* Display text for rtw */
extern char TermTxtSave[5];  /* Display text for save */
extern char TermTxtSave0[6];  /* Display text for save 0 */
extern char TermTxtSave1[6];  /* Display text for save 1 */
extern char TermTxtSave2[6];  /* Display text for save 2 */
extern char TermTxtSave3[6];  /* Display text for save 3 */
extern char TermTxtSave4[6];  /* Display text for save 4 */
extern char TermTxtSave5[6];  /* Display text for save 5 */
extern char TermTxtSave6[6];  /* Display text for save 6 */
extern char TermTxtSave7[6];  /* Display text for save 7 */
extern char TermTxtSave8[6];  /* Display text for save 8 */
extern char TermTxtSave9[6];  /* Display text for save 9 */
extern char TermTxtSaveall[8];  /* Display text for saveall */
extern char TermTxtSbaroff[8];  /* Display text for sbaroff */
extern char TermTxtSbaron[7];  /* Display text for sbaron */
extern char TermTxtScb[4];  /* Display text for scb */
extern char TermTxtSec[4];  /* Display text for seconds */
extern char TermTxtSmf[4];  /* Display text for smf */
extern char TermTxtStatbar[8];  /* Display text for statbar */
extern char TermTxtStw[4];  /* Display text for stw */
extern char TermTxtTaboff[7];  /* Display text for taboff */
extern char TermTxtTabon[6];  /* Display text for tabon */
extern char TermTxtTimezone[9];  /* Display text for timezone */
extern char TermTxtTwfont[7];  /* Display text for twfont */
extern char TermTxtTwh[4];  /* Display text for twh */
extern char TermTxtTwin[5];  /* Display text for twin */
extern char TermTxtTww[4];  /* Display text for tww */
extern char TermTxtTwx0[5];  /* Display text for twx 0 */
extern char TermTxtTwx1[5];  /* Display text for twx 1 */
extern char TermTxtTwy0[5];  /* Display text for twy 0 */
extern char TermTxtTwy1[5];  /* Display text for twy 1 */
extern char TermTxtVt102Off[9];  /* Display text for vt102 off */
extern char TermTxtVt102On[8];  /* Display text for vt102 on */
extern char TermTxtWday[5];  /* Display text for wday */
extern char TermTxtWoy[4];  /* Display text for woy */
extern char TermTxtWoym[5];  /* Display text for woym */
extern char TermTxtXy[3];  /* Display text for xy */
extern char TermTxtXym[4];  /* Display text for xym */
extern char TermTxt1NormalFont80X43[31];  /* Display text for 1 normal font80 x43 */
extern char TermTxt2MicroansiFont91X4[31];  /* Display text for 2 microansi font91 x4 */
extern char TermTxt3NormalFont80X25[31];  /* Display text for 3 normal font80 x25 */
extern char TermTxt4MicroansiFont91X2[31];  /* Display text for 4 microansi font91 x2 */
extern char TermTxt5NormalFont40X25[31];  /* Display text for 5 normal font40 x25 */
extern char TermTxt6Exit[31];  /* Display text for 6 exit */
extern char MenuLabel264[10];  /* Menu label 264 */
extern char MenuLabel265[10];  /* Menu label 265 */
extern char MenuLabel266[10];  /* Menu label 266 */
extern char MenuLabel267[10];  /* Menu label 267 */
extern char TermTxtCom1[14];  /* Display text for com 1 */
extern char TermTxtCom2[11];  /* Display text for com 2 */
extern char TermTxtCom3[11];  /* Display text for com 3 */
extern char TermTxtCom4[11];  /* Display text for com 4 */
extern char TermTxtExit2[10];  /* Display text for exit 2 */
extern char TermTxtHelp2[10];  /* Display text for help 2 */
extern char MenuLabel274[10];  /* Menu label 274 */
extern char MenuLabel275[10];  /* Menu label 275 */
extern char MenuLabel276[10];  /* Menu label 276 */
extern char MenuLabel277[10];  /* Menu label 277 */
extern char MenuLabel278[10];  /* Menu label 278 */
extern char MenuLabel279[10];  /* Menu label 279 */
extern char MenuLabel280[10];  /* Menu label 280 */
extern char MenuLabel281[10];  /* Menu label 281 */
extern char MenuLabel282[10];  /* Menu label 282 */
extern char TermTxt300Baud[17];  /* Display text for 300 baud */
extern char TermTxt1200Baud[16];  /* Display text for 1200 baud */
extern char TermTxt2400Baud[16];  /* Display text for 2400 baud */
extern char TermTxt4800Baud[16];  /* Display text for 4800 baud */
extern char TermTxt9600Baud[16];  /* Display text for 9600 baud */
extern char TermTxt19200Baud[16];  /* Display text for 19200 baud */
extern char TermTxt38400Baud[16];  /* Display text for 38400 baud */
extern char TermTxt57600Baud[16];  /* Display text for 57600 baud */
extern char TermTxt115200Baud[16];  /* Display text for 115200 baud */
extern char MenuLabel292[10];  /* Menu label 292 */
extern char MenuLabel293[10];  /* Menu label 293 */
extern char TermTxt8Bits[14];  /* Display text for 8 bits */
extern char TermTxt7Bits[11];  /* Display text for 7 bits */
extern char MenuLabel296[10];  /* Menu label 296 */
extern char MenuLabel297[10];  /* Menu label 297 */
extern char MenuLabel298[10];  /* Menu label 298 */
extern char TermTxtNoParity[20];  /* Display text for no parity */
extern char TermTxtOddParity[16];  /* Display text for odd parity */
extern char TermTxtEvenParity[17];  /* Display text for even parity */
extern char TermTxtExit3[10];  /* Display text for exit 3 */
extern char TermTxt1Bit[15];  /* Display text for 1 bit */
extern char TermTxt2Bits[12];  /* Display text for 2 bits */
extern char MenuLabel305[10];  /* Menu label 305 */
extern char TermTxtDefault[13];  /* Display text for default */
extern char TermTxtPrefix1[17];  /* Display text for prefix 1 */
extern char TermTxtPrefix2[14];  /* Display text for prefix 2 */
extern char TermTxtPrefix3[14];  /* Display text for prefix 3 */
extern char TermTxtSuffix[17];  /* Display text for suffix */
extern char TermTxtSuffixB[14];  /* Display text for suffix b */
extern char TermTxtSuffixC[15];  /* Display text for suffix c */
extern void far RunAppMenu();
extern void far EditApps();
extern void far EditPrefixes();
extern void far AboutBox();
extern void far DefineVariable();
extern void far ListVariables();
extern void far ShowVariables();
extern void far Download();
extern void far Upload();
extern void far ClearTerminal();
extern void far ResetText();
extern void far ResetTerminal();
extern void far InitModem();
extern void far InitAnswer();
extern void far HelpIndex();
extern void far WriteSetup();
extern void far ViewHistory();
extern void far HistoryInfo();
extern void far KeyMenuBar();
extern void far PickHelp();
extern void far HangUp();
extern void far ManualDial();
extern void far PhoneBook();
extern void far EditDelays();
extern void far EditModem();
extern void far Capture();
extern void far MacroDialog();
extern void far EditPorts();
extern void far PortAddress();
extern void far ToggleAnsi();
extern void far ToggleRip();
extern void far ToggleDoorway();
extern void far ToggleLock();
extern void far TogglePrinter();
extern void far AskExit();
extern void far PortStatus();
extern void far MouseFields();
extern void far MemoryInfo();
extern void far FontMenu();
extern void far EditOptions();
typedef struct {
    unsigned signature[4];  /* Signature */
    int handle, flags;  /* Resource handle, Option bits */
} RipSignature;

RipSignature RipData = { {0x55aa, 0x55aa, 0x55aa, 0x55aa}, -1, 0 };  /* RIP data */
char far *Version = (char far *)&WindowLabel15;  /* Used by AboutBox and Banner */
int Com1Base = 1016;  /* Referenced by InitTerminal */
int Com2Base = 760;  /* Referenced by InitTerminal */
int Com3Base = 1000;  /* Referenced by InitTerminal */
int Com4Base = 744;  /* Referenced by InitTerminal */
char far *RipSyntax = (char far *)&SpecHome;  /* Referenced by FindOpcode */
char far *CmdEraseEol = (char far *)&SpecEraseEol;  /* Command erase end of line */
char far *CmdEraseView = (char far *)&SpecEraseView;  /* Command erase view */
char far *CmdEraseText = (char far *)&SpecEraseText;  /* Command erase text */
char far *CmdColor = (char far *)&SpecColor;  /* Command color */
char far *CmdBorder = (char far *)&SpecBorder;  /* Command border */
char far *CmdMove = (char far *)&SpecMove;  /* Command move */
char far *CmdGoto = (char far *)&SpecGoto;  /* Command goto */
char far *CmdText = (char far *)&SpecText;  /* Command text */
char far *CmdFontStyle = (char far *)&SpecFontStyle;  /* Command font style */
char far *CmdTextStyle = (char far *)&SpecTextStyle;  /* Command text style */
char far *CmdWindow = (char far *)&SpecWindow;  /* Command window */
char far *CmdViewport = (char far *)&SpecViewport;  /* Command viewport */
char far *CmdLine = (char far *)&SpecLine;  /* Command line */
char far *CmdRectangle = (char far *)&SpecRectangle;  /* Command rectangle */
char far *CmdCircle = (char far *)&SpecCircle;  /* Command circle */
char far *CmdArc = (char far *)&SpecArc;  /* Command ARC */
char far *CmdOval = (char far *)&SpecOval;  /* Command oval */
char far *CmdPolygon = (char far *)&SpecPolygon;  /* Command polygon */
char far *CmdBar = (char far *)&SpecBar;  /* Command bar */
char far *CmdFlood = (char far *)&SpecFlood;  /* Command flood */
char far *CmdWriteMode = (char far *)&SpecWriteMode;  /* Command write mode */
char far *CmdEllipse = (char far *)&SpecEllipse;  /* Command ellipse */
char far *CmdFill = (char far *)&SpecFill;  /* Command fill */
char far *CmdFillPattern = (char far *)&SpecFillPattern;  /* Command fill pattern */
char far *CmdFilledPolygon = (char far *)&SpecFilledPolygon;  /* Command filled polygon */
char far *CmdLineStyle = (char far *)&SpecLineStyle;  /* Command line style */
char far *CmdDraw = (char far *)&SpecDraw;  /* Command draw */
char far *CmdPixel = (char far *)&SpecPixel;  /* Command pixel */
char far *CmdPalette = (char far *)&SpecPalette;  /* Command palette */
char far *CmdTextAt = (char far *)&SpecTextAt;  /* Command text at */
char far *CmdArcBox = (char far *)&SpecArcBox;  /* Command ARC box */
char far *CmdOvalBox = (char far *)&SpecOvalBox;  /* Command oval box */
char far *CmdIcon = (char far *)&SpecIcon;  /* Command icon */
char far *CmdMouse = (char far *)&SpecMouse;  /* Command mouse */
char far *CmdRegion = (char far *)&SpecRegion;  /* Command region */
char far *CmdScroll = (char far *)&SpecScroll;  /* Command scroll */
char far *CmdCopy = (char far *)&SpecCopy;  /* Command copy */
char far *CmdPaste = (char far *)&SpecPaste;  /* Command paste */
char far *CmdWriteIcon = (char far *)&SpecWriteIcon;  /* Command write icon */
char far *CmdKillFields = (char far *)&SpecKillFields;  /* Command kill fields */
char far *CmdBeginText = (char far *)&SpecBeginText;  /* Command begin text */
char far *CmdEndText = (char far *)&SpecEndText;  /* Command end text */
char far *CmdRegionText = (char far *)&SpecRegionText;  /* Command region text */
char far *CmdReset = (char far *)&SpecReset;  /* Command reset */
char far *CmdEnd = (char far *)&SpecEnd;  /* Command end */
char far *CmdNoOp = (char far *)&SpecNoOp;  /* Command no op */
char far *CmdButtonStyle = (char far *)&SpecButtonStyle;  /* Command button style */
char far *CmdBezier = (char far *)&SpecBezier;  /* Command bezier */
char far *CmdOvalArc = (char far *)&SpecOvalArc;  /* Command oval ARC */
char far *CmdPie = (char far *)&SpecPie;  /* Command pie */
char far *CmdEllipsePie = (char far *)&SpecEllipsePie;  /* Command ellipse pie */
char far *CmdButton = (char far *)&SpecButton;  /* Command button */
char far *CmdDefine = (char far *)&SpecDefine;  /* Command define */
char far *CmdQuery = (char far *)&SpecQuery;  /* Command query */
char far *CmdGraphics = (char far *)&SpecGraphics;  /* Command graphics */
char far *CmdReadScene = (char far *)&SpecReadScene;  /* Command read scene */
char far *CmdFileQuery = (char far *)&SpecFileQuery;  /* Command file query */
char far *CmdPaletteSlot = (char far *)&SpecPaletteSlot;  /* Command palette slot */
char far *CmdTransfer = (char far *)&SpecTransfer;  /* Command transfer */
char far *CmdHostTransfer = (char far *)&SpecHostTransfer;  /* Command host transfer */
char far *CmdPolyline = (char far *)&SpecPolyline;  /* Command polyline */
unsigned char LastCarrier = 0;  /* Used by ParseArgs and Dial */
unsigned char ButtonFlag = 0;  /* Shared by DrawButton and RipCommand */
unsigned char StatusFlag = 0;  /* Used by ExpandVar and InitTerminal */
char far *TermPromptRiptermPGPtr = (char far *)&TermTxtPromptRiptermPG;  /* Referenced by RunProgram */
int ButtonValue = 0;  /* Shared by DrawButton and RipCommand */
int DrawButtonValue = 0;  /* Referenced by DrawButton */
int DrawButtonValue2 = 2;  /* Referenced by DrawButton */
int DrawButtonValue3 = 768;  /* Referenced by DrawButton */
int DrawButtonValue4 = 3;  /* Referenced by DrawButton */
int DrawButtonValue5 = 15;  /* Referenced by DrawButton */
int DrawButtonValue6 = 0;  /* Referenced by DrawButton */
int DrawButtonValue7 = 15;  /* Referenced by DrawButton */
char TermTxtBackspace[2] = "\010";  /* Display text for DrawButton */
char TermTxtBell[2] = "\007";  /* Display text for DrawButton */
int DrawButtonValue8 = 0;  /* Referenced by DrawButton */
int DrawButtonValue9 = 0;  /* Referenced by DrawButton */
int DrawButtonValue10 = 15;  /* Referenced by DrawButton */
char TermTxtBell2[2] = "\007";  /* Display text for DrawButton */
int HistoryList = 0;  /* Used by AddHistoryText and DropHistory */
char HistoryCountHi[6] = {0};  /* Used by AddHistoryText and FindAgain */
int HistoryHead = 0;                        /* first saved line */
int HistoryHeadSeg = 0;  /* Used by FindAgain and HistoryBottom */
int HistoryTail = 0;                        /* most recent line */
int HistoryTailSeg = 0;  /* Shared by AddHistoryText and HistoryBottom */
char VarList[8] = {0};  /* Referenced by SetVar */
char VariableList[8] = {0};  /* Shared by LookupVar and ListVariables */
char ScriptList[8] = {0};  /* Referenced by ScriptName */
int ScriptHead = 0;  /* Script head */
char ScriptHeadSeg[6] = {0};  /* Script head seg */
int EscapeBuf = 0;  /* Used by DoEscape and ReadEscape */
int EscapeSeg = 0;  /* Escape seg */
int EscapeText = 0;  /* Used by DoEscape and EndEscape */
int EscapeTextSeg = 0;  /* Escape text seg */
int EscapeState = 0;  /* Shared by ReadEscape and InitTerminal */
int EscapeFlag = 0;  /* Referenced by ReadEscape */
int RipArgs = 0;  /* Used by ParseRip and RipCommand */
int RipArgsSeg = 0;  /* RIP arguments seg */
int RipText = 0;  /* Used by ParseRip and RipCommand */
int RipTextSeg = 0;  /* RIP text seg */
int Buttons = 0;  /* Used by ButtonCommand and ButtonAt */
int ButtonsSeg = 0;  /* Buttons seg */
int CaptureBuf = 0;  /* Used by Capture and PauseLog */
int CaptureSeg = 0;  /* Referenced by PauseLog */
int TransferBuf = 0;  /* Used by DrawButton and InitTerminal */
int TransferSeg = 0;  /* Transfer seg */
int InitBuf = 0;  /* Referenced by InitTerminal */
int InitBufSeg = 0;  /* Initialize buffer seg */
unsigned char Doorway = 0;  /* Used by DoEscape and ExpandVar */
int DoEscapeValue = -1;  /* Referenced by DoEscape */
int DoEscapeData[8] = { -1 };               /* saved cursor settings */
char SavedAnsi[18] = {0};  /* Shared by RestoreTextState and SaveTextState */
unsigned char OnlineStart = 0;  /* Used by ParseArgs and ReopenPort */
char HistoryUsed[4] = {0};                  /* storage charged to scrollback */
char far *TermAboutRiptermAltF5Ptr = (char far *)&TermTxtAboutRiptermAltF5;  /* Term about ripterm alt f5 pointer */
MenuItemFlags MenuTable   = { 0, 0, 0, 200 };  /* Menu table */
char far *TermSystemInfoAltF10Ptr = (char far *)&TermTxtSystemInfoAltF10;  /* Term system info alt f10 pointer */
MenuGroup MenuTable2   = GROUP(201);  /* Menu table 2 */
char far *TermHelpSystemF1Ptr = (char far *)&TermTxtHelpSystemF1;  /* Term help system f1 pointer */
MenuItemFlags MenuTable3  = { 0, 0, 0, 202 };  /* Menu table 3 */
char far *TermHelpOnMenusCtrlF1Ptr = (char far *)&TermTxtHelpOnMenusCtrlF1;  /* Term help on menus ctrl f1 pointer */
MenuGroup MenuTable4   = GROUP(203);  /* Menu table 4 */
char far *TermOpenLogFileAltLPtr = (char far *)&TermTxtOpenLogFileAltL;  /* Term open log file alt l pointer */
MenuItemFlags MenuTable5  = { 0, 0, 0, 219 };  /* Menu table 5 */
char far *TermJumpDosAltJPtr = (char far *)&TermTxtJumpDosAltJ;  /* Term jump DOS alt j pointer */
MenuGroup MenuTable6   = GROUP(224);  /* Menu table 6 */
char far *MenuLabel86Ptr = (char far *)&MenuLabel86;  /* Menu label86 pointer */
MenuItemFlags MenuTable7  = { 0, 0, 0, 204 };  /* Menu table 7 */
char far *TermStatusLineAltSpacePtr = (char far *)&TermTxtStatusLineAltSpace;  /* Term status line alt space pointer */
MenuItemFlags MenuTable8  = { 0, 0, 1, 205 };  /* Menu table 8 */
char far *TermButtonHotKeysScrolPtr = (char far *)&TermTxtButtonHotKeysScrol;  /* Term button hot keys scrol pointer */
MenuItemFlags MenuTable9  = { 0, 0, 1, 239 };  /* Menu table 9 */
char far *TermDoorwayModeAltPtr = (char far *)&TermTxtDoorwayModeAlt;  /* Term doorway mode alt pointer */
MenuItemFlags MenuTable10 = { 0, 0, 0, 230 };  /* Menu table 10 */
char far *TermPrinterLogAltPPtr = (char far *)&TermTxtPrinterLogAltP;  /* Term printer log alt p pointer */
MenuGroup MenuTable11  = GROUP(244);  /* Menu table 11 */
char far *TermClearGraphicsWindoPtr = (char far *)&TermTxtClearGraphicsWindo;  /* Term clear graphics windo pointer */
MenuItemFlags MenuTable12 = { 0, 0, 0, 207 };  /* Menu table 12 */
char far *TermClearTextWindowAltPtr = (char far *)&TermTxtClearTextWindowAlt;  /* Term clear text window alt pointer */
MenuItemFlags MenuTable13 = { 0, 0, 0, 208 };  /* Menu table 13 */
char far *TermResetAllWindowsAltPtr = (char far *)&TermTxtResetAllWindowsAlt;  /* Term reset all windows alt pointer */
MenuGroup MenuTable14  = GROUP(209);  /* Menu table 14 */
char far *TermViewScrollbackAltBPtr = (char far *)&TermTxtViewScrollbackAltB;  /* Term view scrollback alt b pointer */
MenuItemFlags MenuTable15 = { 0, 0, 0, 216 };  /* Menu table 15 */
char far *TermKeystrokeMacrosAltPtr = (char far *)&TermTxtKeystrokeMacrosAlt;  /* Term keystroke macros alt pointer */
MenuItemFlags MenuTable16 = { 0, 0, 0, 218 };  /* Menu table 16 */
char far *TermSystemFontAltNPtr = (char far *)&TermTxtSystemFontAltN;  /* Term system font alt n pointer */
MenuItemFlags MenuTable17 = { 0, 0, 0, 228 };  /* Menu table 17 */
char far *TermDialingDirectoryAlPtr = (char far *)&TermTxtDialingDirectoryAl;  /* Term dialing directory al pointer */
MenuItemFlags MenuTable18 = { 0, 0, 0, 536 };  /* Menu table 18 */
char far *MenuLabel99Ptr = (char far *)&MenuLabel99;  /* Menu label99 pointer */
MenuItemFlags MenuTable19 = { 0, 0, 0, 213 };  /* Menu table 19 */
char far *TermHangupModemAltHPtr = (char far *)&TermTxtHangupModemAltH;  /* Term hangup modem alt h pointer */
MenuGroup MenuTable20  = GROUP(214);  /* Menu table 20 */
char far *TermInitializeModemAltPtr = (char far *)&TermTxtInitializeModemAlt;  /* Term initialize modem alt pointer */
MenuItemFlags MenuTable21 = { 0, 0, 0, 226 };  /* Menu table 21 */
char far *TermModemAutoAnswerAltPtr = (char far *)&TermTxtModemAutoAnswerAlt;  /* Term modem auto answer alt pointer */
MenuGroup MenuTable22  = GROUP(227);  /* Menu table 22 */
char far *TermSerialInterruptsAlPtr = (char far *)&TermTxtSerialInterruptsAl;  /* Term serial interrupts al pointer */
MenuItemFlags MenuTable23 = { 0, 0, 0, 222 };  /* Menu table 23 */
char far *TermSerialAddressesAltPtr = (char far *)&TermTxtSerialAddressesAlt;  /* Term serial addresses alt pointer */
MenuItemFlags MenuTable24 = { 0, 0, 0, 237 };  /* Menu table 24 */
char far *TermDownloadFilePgdnPtr = (char far *)&TermTxtDownloadFilePgdn;  /* Term download file pgdn pointer */
MenuItemFlags MenuTable25 = { 0, 0, 0, 220 };  /* Menu table 25 */
char far *TermUploadFilePgupPtr = (char far *)&TermTxtUploadFilePgup;  /* Term upload file pgup pointer */
MenuGroup MenuTable26  = GROUP(221);  /* Menu table 26 */
char far *TermAsciiSettingsAltF7Ptr = (char far *)&TermTxtAsciiSettingsAltF7;  /* Term ASCII settings alt f7 pointer */
TransferMenu MenuTable27 = { {0, 0, 0, 223} };  /* Menu table 27 */
char far *TermCreateVariableAltFPtr = (char far *)&TermTxtCreateVariableAltF;  /* Term create variable alt f pointer */
MenuGroup MenuTable28  = GROUP(234);  /* Menu table 28 */
char far *TermShowVariablesCtrlFPtr = (char far *)&TermTxtShowVariablesCtrlF;  /* Term show variables ctrl f pointer */
MenuItemFlags MenuTable29 = { 0, 0, 0, 235 };  /* Menu table 29 */
char far *TermBuiltVariablesCtrlPtr = (char far *)&TermTxtBuiltVariablesCtrl;  /* Term built variables ctrl pointer */
MenuItemFlags MenuTable30 = { 0, 0, 0, 236 };  /* Menu table 30 */
char far *TermModemSettingsAltOPtr = (char far *)&TermTxtModemSettingsAltO;  /* Term modem settings alt o pointer */
MenuItemFlags MenuTable31 = { 0, 0, 0, 210 };  /* Menu table 31 */
char far *TermGeneralSettingsAltPtr = (char far *)&TermTxtGeneralSettingsAlt;  /* Term general settings alt pointer */
MenuItemFlags MenuTable32 = { 0, 0, 0, 243 };  /* Menu table 32 */
char far *TermModemPrefixesAltUPtr = (char far *)&TermTxtModemPrefixesAltU;  /* Term modem prefixes alt u pointer */
MenuGroup MenuTable33  = GROUP(547);  /* Menu table 33 */
char far *TermSaveSetupAltSPtr = (char far *)&TermTxtSaveSetupAltS;  /* Term save setup alt s pointer */
MenuItemFlags MenuTable34 = { 0, 0, 0, 211 };  /* Menu table 34 */
char far *TermEditApplicationsCtPtr = (char far *)&TermTxtEditApplicationsCt;  /* Term edit applications ct pointer */
MenuItemFlags MenuTable35 = { 0, 0, 0, 240 };  /* Menu table 35 */
char far *TermRunApplicationAltCPtr = (char far *)&TermTxtRunApplicationAltC;  /* Term run application alt c pointer */
MenuItemFlags MenuTable36 = { 0, 0, 0, 241 };  /* Menu table 36 */
char far *MenuTitles = (char far *)&TermTxtProject;  /* Used by KeyMenuBar and MouseMenu */
char MenuCount[2] = "\n";  /* Used by FirstItem and ItemAt */
char far *MenuItems = (char far *)&TermAboutRiptermAltF5Ptr;  /* Used by Capture and PauseLog */
int MenuWidth = 0;                          /* check mark column */
int MenuLeft = 0;  /* Used by DropMenu and MenuAt */
int MenuTop = 0;  /* Shared by MenuAt and CountLines */
int MenuRight = 0;  /* Used by DropMenu and MenuAt */
int MenuBottom = 0;  /* Shared by MenuAt and CountLines */
int MenuImage = -1;  /* Shared by PullDown and CountLines */
int MenuImageSeg = 0;  /* Used by DropMenu and PullDown */
int DropLeft = 0;  /* Used by DropMenu and HiliteItem */
int DropTop = 0;  /* Used by DropMenu and HiliteItem */
int DropRight = 0;  /* Used by HiliteItem and ItemAt */
int DropBottom = 0;  /* Used by ItemAt and MouseMenu */
int MenuValue = 0;  /* Shared by PullDown and CountLines */
char far *TermOptionsPtr = (char far *)&TermTxtOptions;  /* Term options pointer */
char TermTxt014[2] = "\014";  /* Display text for 014 */
char far *Setup = (char far *)&TermStatusLineAltSpacePtr;  /* Used by DoEscape and MenuLocks */
MenuLayout SetupData = { 1, {0}, -1 };      /* Options */
char far *TermModemPtr = (char far *)&TermTxtModem;  /* Term modem pointer */
char TermTxtTab[2] = "\t";  /* Display text for tab */
char far *TermTermDialingDirectoryAlPt = (char far
    *)&TermDialingDirectoryAlPtr;
MenuLayout SetupData2 = { 0, {0}, -1 };     /* Modem */
char far *TermTransferPtr = (char far *)&TermTxtTransfer;  /* Term transfer pointer */
int SetupWord = 4;  /* Setup word */
char far *TermTermDownloadFilePgdnPtrP = (char far *)&TermDownloadFilePgdnPtr;  /* Term term download file pgdn pointer p */
MenuLayout SetupData3 = { 0, {0}, -1 };     /* Transfer */
char far *TermDataPtr = (char far *)&TermTxtData;  /* Term data pointer */
int SetupWord2 = 4;  /* Setup word 2 */
char far *TermTermCreateVariableAltFPt = (char far
    *)&TermCreateVariableAltFPtr;
MenuLayout SetupData4 = { 0, {0}, -1 };     /* Data */
char far *TermSetupPtr = (char far *)&TermTxtSetup;  /* Term setup pointer */
int SetupWord3 = 5;  /* Setup word 3 */
char far *TermTermModemSettingsAltOPtr = (char far *)&TermModemSettingsAltOPtr;  /* Term term modem settings alt o pointer */
MenuLayout SetupData5 = { 0, {0}, -1 };     /* Setup */
char far *TermExternalPtr = (char far *)&TermTxtExternal;  /* Term external pointer */
int SetupWord4 = 2;  /* Setup word 4 */
char far *TermTermEditApplicationsCtPt = (char far
    *)&TermEditApplicationsCtPtr;
MenuLayout SetupData6 = { 0, {0}, -1 };     /* External */
unsigned char TerminalFlag = 0;  /* Used by ParseArgs and InitTerminal */
int ComPort = 0;                            /* active serial port */
int ComPortSeg = 0;  /* Used by StartPort and LoadClipboard */
unsigned char DefaultPort = 1;  /* Used by LoadConfig and FirstSetup */
unsigned char DefaultParity = 0;  /* Used by LoadConfig and ApplyModem */
unsigned char DefaultStops = 1;  /* Used by LoadConfig and ApplyModem */
unsigned char DefaultBits = 8;  /* Used by LoadConfig and ApplyModem */
int DefaultBaud = 2400;  /* Used by LoadConfig and FirstSetup */
int DefaultBaudHi = 0;  /* Used by GetModem and LoadModem */
int PortNumber = 1;  /* Used by ResetPortMode and SetPortMode */
int Parity = 0;  /* Used by StartPort and LoadConfig */
int StopBits = 1;  /* Used by StartPort and LoadConfig */
char DataBits[2] = "\010";  /* Used by StartPort and LoadConfig */
int LoadConfigValue = 0;  /* Referenced by LoadConfig */
char ConfigLf[2] = "\n";  /* Referenced by StoreModem */
int ConfigZero = 0;  /* Referenced by StoreModem */
int DefaultDuplex = 1;  /* Used by LoadConfig and ApplyModem */
int DefaultZoom = 1;  /* Used by LoadConfig and LoadModem */
ModemDefaults DefaultStatus = { 1, 'T' };  /* Used by LoadModem and StoreModem */
int DefaultModem = 1;  /* Used by LoadConfig and ClearEntry */
char AnswerString[45] = "AT S0=1^M";  /* Used by LoadConfig and LoadModem */
char InitString[45] = "AT &C1 &D2 E1 V1 X4^M";  /* Used by LoadConfig and LoadModem */
char ResetCommand[45] = "AT Z^M";  /* Used by LoadConfig and LoadModem */
int DefaultCrLf = 0;  /* Used by LoadConfig and LoadModem */
char DialTimeout[4] = "45";  /* Used by LoadConfig and LoadModem */
int HistoryLimit = 16384;  /* Used by DropHistory and GetOptions */
int HistoryLimitHi = 0;  /* Referenced by StartPort */
int PortIrqs[2] = {  /* Referenced by EditPorts */
    4,3};
int LoadConfigValue2 = 4;  /* Referenced by LoadConfig */
int LoadConfigValue3 = 3;  /* Referenced by LoadConfig */
int LineDelay = 3;  /* Used by SendAsciiFile and GetDelays */
int CharacterDelay = 0;  /* Used by SendAsciiFile and GetDelays */
int SetupFont = 0;  /* Used by LoadConfig and LoadModem */
int Keyboard101 = 0;  /* Used by GetOptions and PutOptions */
int BaudRate = 2400;                        /* current line speed */
int BaudRateHi = 0;  /* Shared by StartPort and LoadModem */
int FlowFlags = 2;  /* Used by StartPort and LoadConfig */
unsigned char QuietBell = 0;  /* Used by GetOptions and PutOptions */
unsigned char DtrHangup = 1;  /* Used by HangUp and ApplyModem */
unsigned char PhoneDetail = 0;  /* Used by StartPort and FormatEntry */
unsigned char DataSecurity = 1;  /* Used by RunApp and HostTransfer */
int Com1Addr = 1016;  /* Referenced by InitTerminal */
int Com2Addr = 760;  /* Referenced by InitTerminal */
int Com3Addr = 1000;  /* Shared by LoadConfig and InitTerminal */
int Com4Addr = 744;  /* Shared by LoadConfig and InitTerminal */
unsigned char Vt102 = 0;  /* Used by DeleteLines and DoEscape */
unsigned char PortLocked = 0;  /* Used by Dial and ApplyModem */
unsigned char HotKeysOff = 0;  /* Used by GetOptions and PutOptions */
char PrefixA[36] = "ATDT";  /* Used by LoadConfig and DialString */
char PrefixB[36] = "ATDP";  /* Used by LoadConfig and GetPrefixes */
char PrefixC[36] = "ATDT 9,";  /* Used by LoadConfig and GetPrefixes */
char SuffixA[16] = "^M";  /* Used by LoadConfig and DialString */
char SuffixB[16] = "^M";  /* Used by LoadConfig and GetPrefixes */
char SuffixC[16] = "^M";  /* Used by LoadConfig and GetPrefixes */
unsigned char DialPrefix = 0;  /* Used by DialString and GetPrefixes */
unsigned char DialSuffix = 0;  /* Used by DialString and GetPrefixes */
unsigned char RecoveryOff = 0;  /* Used by GetOptions and PutOptions */
unsigned char SwapMemory = 1;  /* Used by GetOptions and PutOptions */
unsigned char AutoZOff = 0;  /* Used by GetOptions and PutOptions */
unsigned char FieldSelectOff = 0;  /* Used by LoadConfig and LoadModem */
char DownloadDir[61] = {0};  /* Used by GetOptions and PutOptions */
char UploadDir[61] = {0};  /* Used by GetOptions and PutOptions */
int PrinterPort = 0;                        /* zero disables printing */
unsigned char LeaveDtr = 0;  /* Used by Dial and CloseTerminal */
unsigned char BlankLineMode = 0;  /* Used by SendAsciiFile and GetDelays */
unsigned char QuietKeys = 0;  /* Used by GetOptions and PutOptions */
int LoadConfigValue4 = 3;  /* Referenced by LoadConfig */
unsigned char AboutFlag = 2;  /* Shared by AboutBox and LoadConfig */
unsigned char AboutFlag2 = 3;  /* Shared by AboutBox and LoadConfig */
unsigned char AboutFlag3 = 15;  /* Shared by AboutBox and LoadConfig */
char TermTxtBackspace2[13] = "\010";  /* Display text for AboutBox */
int PenColor = 15;                          /* current drawing color */
int FillColor = 15;  /* Used by PullDown and InitPen */
int TextColor = 15;  /* Referenced by InitPen */
int FillStyle = 1;  /* Used by PullDown and InitPen */
int TextFace = 0;  /* Used by DrawButton and MissingIcon */
int CharSize = 0;                           /* BGI text multiplier */
int TextDir = 0;  /* Shared by ApplyPen and RipCommand */
int WriteMode = 0;  /* Used by InitPen and ApplyPen */
int LineStyle = 0;  /* Used by InitPen and ApplyPen */
int LineWidth = 1;  /* Used by InitPen and ApplyPen */
int LineMask = 0;                           /* user line pattern */
int FillPattern[4] = {                      /* eight rows of fill bits */
    -1,-1,-1,-1};
int LeaveTerminal = 0;  /* Referenced by Terminal */
int RipArgCount = 0;  /* Shared by ParseRip and RipCommand */
int RipFile = 0;  /* Used by AsciiPoll and PlayRip */
char TransferPath[4] = {0};  /* Shared by OpenDownload and OpenUpload */
int MessageBuf = 0;                         /* temporary dialog text */
int MessageSeg = 0;  /* Shared by KeyMenuBar and CopyFile */
int RipBuffer = 0;                          /* incoming command */
int RipBufSeg = 0;  /* RIP buffer seg */
int RipLength = 0;                          /* characters collected */
unsigned char ReplyState = 0;  /* Used by Dial and ResetReply */
unsigned char ReplyFlag = 0;  /* Shared by ResetReply and Terminal */
unsigned char ReplyCode = 0;  /* Shared by ResetReply and Terminal */
unsigned char ReplyMode = 0;  /* Shared by ResetReply and Terminal */
unsigned char ReplyEnd = 0;  /* Shared by ResetReply and Terminal */
int HostBuffer = 0;                         /* host command work area */
int HostBufSeg = 0;  /* Used by FoldReply and UpperHost */
int ClipImage = 0;  /* Used by DrawButton and CopyImage */
char ClipSegment[6] = {0};  /* Shared by ExpandVar and LoadClipboard */
char InitBuffersBuf[4] = {0};  /* Referenced by InitBuffers */
int GraphicsMode = 0;  /* Used by PauseLog and LoadConfig */
unsigned char CopyImageFlag = 0;  /* Referenced by CopyImage */
char EndGraphicsBuf[4] = {0};  /* Referenced by EndGraphics */
char HelpFile[4] = {0};  /* Used by CloseHelp and OpenHelp */
int HelpOffsets[3] = {  /* Shared by OpenHelp and ReadHelp */
    -1,0,0};
int RipPalette[16] = {  /* Used by LoadPalette and StartGraphics */
    0,1,2,3,4,5,20,7,56,57,58,59,60,61,62,63};
unsigned char ButtonCount = 0;              /* active mouse fields */
unsigned char TitleEnabled = 1;  /* Used by ParseArgs and Terminal */
unsigned char CmdlineFlag = 1;  /* Shared by ParseArgs and InitTerminal */
unsigned char StatusFlag2 = 0;  /* Shared by InitTerminal and DrawStatus */
char ModemInit[45] = "AT &C1 &D2 E1 V1 X4^M";  /* Used by InitModem and ReopenPort */
char ModemAnswer[45] = "AT S0=1^M";  /* Used by InitAnswer and LoadConfig */
char ResetString[45] = "AT Z^M";  /* Used by LoadConfig and AskExit */
char DialTime[4] = "45";  /* Used by LoadConfig and DialDefaults */
unsigned char FullDuplex = 1;  /* Used by LoadConfig and ApplyModem */
unsigned char CursorCol = 0;                /* relative to the text window */
unsigned char CursorRow = 0;  /* Used by DeleteChars and DeleteLines */
unsigned char WrapPending = 0;  /* Used by DoEscape and RestoreTextState */
int GraphLeft = 0;  /* Used by DrawButton and CopyImage */
int GraphTop = 0;  /* Used by DrawButton and CopyImage */
int GraphRight = 639;  /* Used by DrawButton and ClearTerminal */
int GraphBottom = 349;  /* Used by DrawButton and ClearTerminal */
unsigned char TextLeft = 0;  /* Used by DeleteChars and DeleteLines */
unsigned char TextRight = 79;  /* Used by DeleteChars and DeleteLines */
unsigned char TextTop = 0;  /* Used by DeleteChars and DeleteLines */
unsigned char TextBottom = 42;  /* Used by EraseScreen and BlinkCaret */
unsigned char TextCols = 80;                /* columns in the text window */
unsigned char TextRows = 43;  /* Used by DeleteLines and DoEscape */
unsigned char ScrollTop = 0;                /* first scrolling row */
unsigned char ScrollBottom = 42;  /* Used by DeleteLines and DoEscape */
unsigned char SavedCol = 0;  /* Shared by RestoreTextState and SaveTextState */
unsigned char SavedRow = 0;  /* Shared by RestoreTextState and SaveTextState */
unsigned char VarFlag2 = 1;  /* Shared by RestoreTextState and SaveTextState */
unsigned char SavedWrap = 0;  /* Shared by RestoreTextState and SaveTextState */
unsigned char SavedLeft = 0;  /* Shared by RestoreTextState and SaveTextState */
unsigned char SavedRight = 79;  /* Shared by RestoreTextState and SaveTextState */
unsigned char SavedTop = 0;  /* Shared by RestoreTextState and SaveTextState */
unsigned char SavedBottom = 42;  /* Shared by RestoreTextState and SaveTextState */
unsigned char SavedCols = 80;  /* Shared by RestoreTextState and SaveTextState */
unsigned char SavedRows = 43;  /* Shared by RestoreTextState and SaveTextState */
unsigned char SavedScrollTop = 0;  /* Shared by RestoreTextState and SaveTextState */
unsigned char SavedScrollBottom = 42;  /* Shared by RestoreTextState and SaveTextState */
unsigned char VarFlag3 = 0;  /* Shared by RestoreTextState and SaveTextState */
unsigned char ResetScreenFlag = 80;  /* Referenced by ResetScreen */
ScreenSizes ResetScreenData = {             /* text columns and rows */
    43, { {91,43}, {80,25}, {91,25}, {40,25} }
};
int MouseX = -1;  /* Shared by ResumeMouse and SuspendMouse */
int MouseY = -1;  /* Shared by ResumeMouse and SuspendMouse */
int AutoWrap = 21505;  /* Used by DoEscape and PortStatus */
unsigned char UseModem = 1;                 /* modem commands enabled */
unsigned char AddCrLf = 0;  /* Used by LoadConfig and ApplyModem */
int LogFile = 0;                            /* session capture stream */
int LogFileSeg = 0;  /* Referenced by PauseLog */
int TermoutValue = 0;  /* Shared by PauseLog and CaptureChar */
int PauseLogValue = 0;  /* Referenced by PauseLog */
unsigned char ShellFlag = 0;  /* Used by StartPort and CloseTerminal */
unsigned char FontWidths = 8;  /* Used by FontMetrics and CellWidth */
ScreenSizes FontHeights = {                 /* character cells in dots */
    8, { {7,8}, {8,14}, {7,14}, {16,14} }
};
unsigned char FontNumber = 0;               /* current system face */
unsigned char DefaultFont = 0;  /* Used by LoadConfig and FontMenu */
unsigned char FlowControl = 2;  /* Used by LoadConfig and ApplyModem */
int FontSteps[5] = {  /* Used by FontMetrics and ScrollDown */
    8,8,14,14,14};
int FontSizes[5] = {  /* Referenced by FontMetrics */
    36,36,60,60,116};
int FontreadValue = 0;  /* Used by ReadFont and MakeGlyph */
int GlyphValue = 0;  /* Glyph value */
char FontData[4] = {0};  /* Used by ReadFont and FindFont */
int FontHandle = -1;  /* Used by ReadFont and CloseFonts */
int FontCount = 0;  /* Shared by FindFont and OpenFonts */
int StartupValue = 0;  /* Shared by FindFont and InitTerminal */
int DialValue5 = 0;  /* Referenced by Dial */
int DialValue6 = 0;  /* Dial value 6 */
char ResourceBuf[4] = {0};  /* Used by BindImages and FreeImages */
char ResourceBuf2[4] = {0};  /* Used by BindImages and FreeImages */
char ResourceBuf3[4] = {0};  /* Used by BindImages and FreeImages */
char ResourceBuf4[4] = {0};  /* Used by BindImages and FreeImages */
char ResourceBuf5[4] = {0};  /* Used by BindImages and FreeImages */
char ResourceBuf6[4] = {0};  /* Used by BindImages and FreeImages */
char ResourceBuf7[4] = {0};  /* Used by BindImages and FreeImages */
char ResourceBuf8[4] = {0};  /* Used by BindImages and FreeImages */
char ResourceBuf9[4] = {0};  /* Used by BindImages and FreeImages */
char ResourceBuf10[4] = {0};  /* Used by BindImages and FreeImages */
char ResourceBuf11[4] = {0};  /* Used by BindImages and FreeImages */
char ResourceBuf12[4] = {0};  /* Used by BindImages and FreeImages */
char ResourceBuf13[4] = {0};  /* Used by BindImages and FreeImages */
char ResourceBuf14[8] = {0};  /* Used by BindImages and FreeImages */
unsigned char CaretEnabled = 1;  /* Used by BlinkCaret and ShowCaret */
char ViewHistoryBuf[6] = {0};  /* Referenced by ViewHistory */
char BindImagesBuf[12] = {0};  /* Referenced by BindImages */
char far *WindowLabel16Ptr = (char far *)&WindowLabel16;  /* Window label16 pointer */
LabelIcon ResourceData = {  /* Resource data */
    LABEL(0, 0), { 91, 0, 0 }                       /* Button strip */
};
char BindImagesBuf2[12] = {0};  /* Referenced by BindImages */
char far *WindowLabel16Ptr2 = (char far *)&WindowLabel16;  /* Window label16 pointer 2 */
LabelIcon ResourceData2 = {  /* Resource data 2 */
    LABEL(0, 0), { 147, 0, 0 }
};
char BindImagesBuf3[12] = {0};  /* Referenced by BindImages */
char far *WindowLabel16Ptr3 = (char far *)&WindowLabel16;  /* Window label16 pointer 3 */
LabelIcon ResourceData3 = {  /* Resource data 3 */
    LABEL(0, 0), { 203, 0, 0 }
};
char BindImagesBuf4[12] = {0};  /* Referenced by BindImages */
char far *WindowLabel16Ptr4 = (char far *)&WindowLabel16;  /* Window label16 pointer 4 */
LabelIcon ResourceData4 = {  /* Resource data 4 */
    LABEL(0, 0), { 259, 0, 0 }
};
char BindImagesBuf5[12] = {0};  /* Referenced by BindImages */
char far *WindowLabel16Ptr5 = (char far *)&WindowLabel16;  /* Window label16 pointer 5 */
LabelIcon ResourceData5 = {  /* Resource data 5 */
    LABEL(0, 0), { 315, 0, 0 }
};
char BindImagesBuf6[12] = {0};  /* Referenced by BindImages */
char far *WindowLabel16Ptr6 = (char far *)&WindowLabel16;  /* Window label16 pointer 6 */
LabelIcon ResourceData6 = {  /* Resource data 6 */
    LABEL(0, 0), { 371, 0, 0 }
};
char BindImagesBuf7[12] = {0};  /* Referenced by BindImages */
char far *WindowLabel16Ptr7 = (char far *)&WindowLabel16;  /* Window label16 pointer 7 */
LabelIcon ResourceData7 = {  /* Resource data 7 */
    LABEL(0, 0), { 427, 0, 0 }
};
char BindImagesBuf8[12] = {0};  /* Referenced by BindImages */
char far *WindowLabel16Ptr8 = (char far *)&WindowLabel16;  /* Window label16 pointer 8 */
LabelIcon ResourceData8 = {  /* Resource data 8 */
    LABEL(0, 0), { 483, 0, 0 }
};
char BindImagesBuf9[12] = {0};  /* Referenced by BindImages */
char far *WindowLabel16Ptr9 = (char far *)&WindowLabel16;  /* Window label16 pointer 9 */
LabelIcon ResourceData9 = {  /* Resource data 9 */
    LABEL(0, 0), { 509, 0, 0 }
};
char BindImagesBuf10[12] = {0};  /* Referenced by BindImages */
char far *WindowLabel16Ptr10 = (char far *)&WindowLabel16;  /* Window label16 pointer 10 */
LabelIcon ResourceData10 = {  /* Resource data 10 */
    LABEL(0, 0), { 535, 0, 0 }
};
char BindImagesBuf11[12] = {0};  /* Referenced by BindImages */
char far *WindowLabel16Ptr11 = (char far *)&WindowLabel16;  /* Window label16 pointer 11 */
LabelIcon ResourceData11 = {  /* Resource data 11 */
    LABEL(0, 0), { 561, 0, 0 }
};
char BindImagesBuf12[12] = {0};  /* Referenced by BindImages */
char far *WindowLabel16Ptr12 = (char far *)&WindowLabel16;  /* Window label16 pointer 12 */
LabelIcon ResourceData12 = {  /* Resource data 12 */
    LABEL(0, 0), { 587, 0, 0 }
};
char BindImagesBuf13[12] = {0};  /* Referenced by BindImages */
char far *WindowLabel16Ptr13 = (char far *)&WindowLabel16;  /* Window label16 pointer 13 */
LabelIcon ResourceData13 = {  /* Resource data 13 */
    LABEL(0, 0), { 613, 0, 0 }
};
char BindImagesBuf14[12] = {0};  /* Referenced by BindImages */
char far *WindowLabel16Ptr14 = (char far *)&WindowLabel16;  /* Window label16 pointer 14 */
ButtonStyle ResourceCtrl = LABEL(0, 0);  /* Resource ctrl */
int ClipReady = 0;                          /* image on clipboard */
int RipCommandValue = 0;  /* Referenced by RipCommand */
int RipCommandValue2 = 0;  /* Referenced by RipCommand */
int PhoneHandle = -1;                       /* open directory or -1 */
unsigned char FirstEntry = 0;               /* first visible phone entry */
unsigned char PhoneBookFlag = 0;  /* Referenced by PhoneBook */
char Marked[9] = {0};                       /* directory selections */
char PhoneDownBuf[75] = {0};  /* Referenced by PhoneDown */
int PhoneValue = 0;  /* Shared by PhoneDown and PhoneUp */
char PhoneBuf[14] = {0};  /* Phone buffer */
char PhoneBuf2[4] = {0};  /* Shared by AllocRows and FreeRows */
char PhoneBuf3[4] = {0};  /* Shared by AllocRows and FreeRows */
char PhoneBuf4[4] = {0};  /* Shared by AllocRows and FreeRows */
char PhoneBuf5[4] = {0};  /* Shared by AllocRows and FreeRows */
char PhoneBuf6[4] = {0};  /* Shared by AllocRows and FreeRows */
char PhoneBuf7[4] = {0};  /* Shared by AllocRows and FreeRows */
char PhoneBuf8[4] = {0};  /* Shared by AllocRows and FreeRows */
char PhoneBuf9[4] = {0};  /* Shared by AllocRows and FreeRows */
char PhoneBuf10[4] = {0};  /* Shared by AllocRows and FreeRows */
char PhoneBuf11[4] = {0};  /* Shared by AllocRows and FreeRows */
char TermTxt250[2] = "\250";  /* Display text for EditEntries */
int PhoneTable[8] = {  /* Phone table */
    21,0,0,0,0,0,0,0};
int PhoneRow = 0;  /* Used by RowText and SetPhoneRow */
char PhoneBuf12[8] = {0};  /* Referenced by OpenDirectory */
StateButton PhoneMark = {  /* Used by MarkEntry and PhoneBook */
    { {0}, {0,0,-1} }, BUTTON(40, 50, 1)            /* Dialing directory */
};
int PhoneValue2 = 0;  /* Shared by AllocRows and FormatEntry */
char PhoneUpBuf[8] = {0};  /* Phone up buffer */
StateButton PhoneRowState = {  /* Used by LoadPage and MarkRange */
    ROW_KEY(2), BUTTON(40, 66, 1)
};
ListRow AllocRowsCtrl = {  /* Referenced by AllocRows */
    0, { 0, 0, ROW_KEY(3) }, BUTTON(40, 82, 1)
};
ListRow AllocRowsCtrl2 = {  /* Referenced by AllocRows */
    0, { 0, 0, ROW_KEY(4) }, BUTTON(40, 98, 1)
};
ListRow AllocRowsCtrl3 = {  /* Referenced by AllocRows */
    0, { 0, 0, ROW_KEY(5) }, BUTTON(40, 114, 1)
};
ListRow AllocRowsCtrl4 = {  /* Referenced by AllocRows */
    0, { 0, 0, ROW_KEY(6) }, BUTTON(40, 130, 1)
};
ListRow AllocRowsCtrl5 = {  /* Referenced by AllocRows */
    0, { 0, 0, ROW_KEY(7) }, BUTTON(40, 146, 1)
};
ListRow AllocRowsCtrl6 = {  /* Referenced by AllocRows */
    0, { 0, 0, ROW_KEY(8) }, BUTTON(40, 162, 1)
};
ListRow AllocRowsCtrl7 = {  /* Referenced by AllocRows */
    0, { 0, 0, ROW_KEY(9) }, BUTTON(40, 178, 1)
};
ListRow AllocRowsCtrl8 = {  /* Referenced by AllocRows */
    0, { 0, 0, ROW_KEY(10) }, BUTTON(40, 194, 1)
};
int PhoneValue3 = 0;  /* Referenced by AllocRows */
char PhoneDownBuf2[8] = {0};  /* Phone down buffer 2 */
StateButton PhoneDownCtrl = {  /* Phone down ctrl */
    ROW_KEY(11), BUTTON(72, -73, 0)                 /* Edit */
};
char far *TermEditPtr = (char far *)&TermTxtEdit;  /* Term edit pointer */
LabelButton PhoneCtrl = {  /* Phone ctrl */
    LABEL(0, 0), BUTTON(220, -48, 0)                /* Kill */
};
char far *TermKillPtr = (char far *)&TermTxtKill;  /* Term kill pointer */
LabelButton PhoneCtrl2 = {  /* Phone ctrl 2 */
    LABEL(0, 0), BUTTON(294, -73, 0)                /* Save as */
};
char far *TermSaveasPtr = (char far *)&TermTxtSaveas;  /* Term saveas pointer */
LabelButton PhoneCtrl3 = {  /* Phone ctrl 3 */
    LABEL(0, 0), BUTTON(368, -73, 0)                /* Load */
};
char far *TermLoadPtr = (char far *)&TermTxtLoad;  /* Term load pointer */
LabelButton PhoneCtrl4 = {  /* Phone ctrl 4 */
    LABEL(0, 0), BUTTON(442, -73, 0)                /* Find */
};
char far *TermFindPtr = (char far *)&TermTxtFind;  /* Term find pointer */
LabelButton PhoneCtrl5 = {  /* Phone ctrl 5 */
    LABEL(0, 0), BUTTON(294, -48, 0)                /* Print */
};
char far *TermPrintPtr = (char far *)&TermTxtPrint;  /* Term print pointer */
LabelIcon PhoneData = {  /* Phone data */
    LABEL(0, 0), { 528, 50, 0 }
};
char far *TermButtonImagePart4Ptr = (char far *)&ButtonImagePart4;  /* Term button image part4 pointer */
ScrollIcon PhoneCtrl6 = {  /* Phone ctrl 6 */
    0, { PICTURE(0), { 528, 194, 0 } }              /* Down */
};
char far *TermButtonImagePart2Ptr = (char far *)&ButtonImagePart2;  /* Term button image part2 pointer */
ScrollIcon PhoneCtrl7 = {  /* Phone ctrl 7 */
    0, { PICTURE(0), { 528, 66, 0 } }               /* Page up */
};
char far *TermButtonImagePart7Ptr = (char far *)&ButtonImagePart7;  /* Term button image part7 pointer */
ScrollIcon PhoneCtrl8 = {  /* Phone ctrl 8 */
    0, { PICTURE(0), { 528, 178, 0 } }              /* Page down */
};
char far *TermButtonImagePart5Ptr = (char far *)&ButtonImagePart5;  /* Term button image part5 pointer */
ScrollButton PhoneData2 = {  /* Phone data 2 */
    0, PICTURE(0), BUTTON(72, -48, 0)               /* Dial */
};
char far *TermDialPtr = (char far *)&TermTxtDial;  /* Term dial pointer */
typedef struct {
    int limit;  /* Upper bound */
    char far *text;  /* Text buffer */
    ButtonKey key;  /* Key code */
} DialKey;

DialKey PhoneData3 = { 0, 0, {0,0,-1,1,0,0} };  /* Phone data 3 */
typedef struct {
    ButtonEdit edit;  /* Edit */
    ButtonHead next;  /* Link to the next entry */
} DialEdit;

DialEdit PhoneData4 = { {1,0,-1}, BUTTON(146, -48, 0) };  /* Shared by PhoneBook and ShowMarks */
char far *TermCancelPtr = (char far *)&TermTxtCancel;  /* Term cancel pointer */
LabelButton PhoneCtrl9 = {  /* Phone ctrl 9 */
    LABEL(0, 0), BUTTON(146, -73, 0)                /* Mark */
};
char far *TermMarkPtr = (char far *)&TermTxtMark;  /* Term mark pointer */
LabelButton PhoneCtrl10 = {  /* Phone ctrl 10 */
    LABEL(0, 0), BUTTON(220, -73, 0)                /* Unmark */
};
char far *TermUnmarkPtr = (char far *)&TermTxtUnmark;  /* Term unmark pointer */
LabelButton PhoneCtrl11 = {  /* Phone ctrl 11 */
    LABEL(0, 0), BUTTON(368, -48, 0)                /* Toggle */
};
char far *TermTogglePtr = (char far *)&TermTxtToggle;  /* Term toggle pointer */
LabelButton PhoneCtrl12 = {  /* Phone ctrl 12 */
    LABEL(0, 0), BUTTON(442, -48, 0)                /* Help */
};
char far *TermHelpPtr = (char far *)&TermTxtHelp;  /* Term help pointer */
ButtonStyle PhoneCtrl13 = LABEL(0, 0);  /* Phone ctrl 13 */
char TermTxtRiptermPho[128] = "RIPTERM.PHO";  /* Display text for ParseArgs */
char far *TermDialingDirectoryXxPtr = (char far *)&TermTxtDialingDirectoryXx;  /* Referenced by OpenDirectory */
int PhoneioValue = 0;  /* Shared by CopyEntries and ReadDirectory */
int PrintListMode = 0;  /* Shared by PrintDirectory and PrintEntry */
unsigned char LogPaused = 0;  /* Used by PauseLog and StatusText */
unsigned char CmdlineFlag2 = 0;  /* Used by ParseArgs and StartPort */
char ConfigFile[128] = {0};  /* Used by ParseArgs and LoadConfig */
int StartupEntry = -1;  /* Shared by ParseArgs and Terminal */
unsigned char TransferPending = 0;  /* Used by Terminal and AutoZmodem */
char far *ReceiveProtocols = (char far *)&TermTxtAsciiText;  /* Shared by Download and Upload */
char far *TermXmodemPtr = (char far *)&TermTxtXmodem;  /* Term xmodem pointer */
char far *TermXmodemCrcPtr = (char far *)&TermTxtXmodemCrc;  /* Term xmodem CRC pointer */
char far *TermXmodem1KPtr = (char far *)&TermTxtXmodem1K;  /* Term xmodem1 k pointer */
char far *TermXmodem1KGPtr = (char far *)&TermTxtXmodem1KG;  /* Term xmodem1 kg pointer */
char far *TermYmodemBatchPtr = (char far *)&TermTxtYmodemBatch;  /* Term ymodem batch pointer */
char far *TermYmodemGPtr = (char far *)&TermTxtYmodemG;  /* Term ymodem g pointer */
char far *TermZmodemPtr = (char far *)&TermTxtZmodem;  /* Term ZMODEM pointer */
char far *TermKermitPtr = (char far *)&TermTxtKermit;  /* Term kermit pointer */
char far *TermExitPtr = (char far *)&TermTxtExit;  /* Term exit pointer */
char far *SendProtocols = (char far *)&TermTxtAsciiText2;  /* Shared by Download and Upload */
char far *TermXModemChecksumPtr = (char far *)&TermTxtXModemChecksum;  /* Term x modem checksum pointer */
char far *TermXmodemCrc2Ptr = (char far *)&TermTxtXmodemCrc2;  /* Term xmodem crc2 pointer */
char far *TermXModem1K2Ptr = (char far *)&TermTxtXModem1K2;  /* Term x modem1 k2 pointer */
char far *TermXModem1KG2Ptr = (char far *)&TermTxtXModem1KG2;  /* Term x modem1 kg2 pointer */
char far *TermYModemPtr = (char far *)&TermTxtYModem;  /* Term y modem pointer */
char far *TermYModemG2Ptr = (char far *)&TermTxtYModemG2;  /* Term y modem g2 pointer */
char far *TermZModem2Ptr = (char far *)&TermTxtZModem2;  /* Term z modem2 pointer */
char far *TermKermit2Ptr = (char far *)&TermTxtKermit2;  /* Term kermit2 pointer */
char far *WindowLabel16Ptr15 = (char far *)&WindowLabel16;  /* Window label16 pointer 15 */
char ReceivedList[8] = {0};  /* Shared by ReceivedFile and OpenDownload */
int ReceivedHead = 0;  /* Referenced by ReceivedFile */
int ReceivedHeadSeg = 0;  /* Referenced by ReceivedFile */
int ReceivedTail = 0;  /* Referenced by OpenDownload */
int ReceivedTailSeg = 0;  /* Received tail seg */
char UploadList[8] = {0};  /* Used by AutoZmodem and Download */
char UploadHead[4] = {0};  /* Referenced by RunExtension */
int UploadTail = 0;  /* Used by AutoZmodem and Download */
int UploadTailSeg = 0;  /* Upload tail seg */
int TransferCount = -1;  /* Shared by TransferWindow and UpdateXfer */
int TransferCountHi = -1;  /* Referenced by TransferWindow */
int FilePos = -1;  /* Used by TransferWindow and ProgressBar */
int FilePosHi = -1;  /* Used by TransferWindow and ProgressBar */
int FileSize = -1;  /* Used by FileType and ConvertTelemate */
int FileSizeHi = -1;  /* Used by TransferWindow and ProgressBar */
int StartTime = -1;  /* Used by TransferWindow and ShowRate */
int StartTimeHi = -1;  /* Shared by TransferWindow and ShowRate */
int LastTime = -1;  /* Used by TransferWindow and ShowRate */
int LastTimeHi = -1;  /* Shared by TransferWindow and ShowRate */
int XferwinValue = -1;  /* Shared by ShowNumber and ShowTime */
int XferwinValue2 = -1;  /* Shared by ShowNumber and ShowTime */
int XferwinValue3 = -1;  /* Shared by TransferWindow and UpdateXfer */
int XferwinValue4 = -1;  /* Used by TransferWindow and OpenDownload */
int XferFrame = 0;  /* Used by TransferWindow and FileFrame */
int XferMode = 0;  /* Used by AutoZmodem and Download */
int VarFile = 0;                            /* text variable database */
int VarFileSeg = 0;  /* Shared by GetVariable and PutVariable */
int VarRecord = 0;  /* Used by CloseVariables and GetVariable */
int VarRecordSeg = 0;  /* Shared by GetVariable and PutVariable */
char FieldList[80] = {0};                   /* pointers to field strings */
char far *HostNames = (char far *)&MenuLabel157;  /* Shared by ExpandVar and ShowVariables */
int HostWord = 11;  /* Host word */
char far *HostAlarmName = (char far *)&TermTxtAlarm;  /* Host alarm name */
char HostAlarmId[2] = "d";  /* Host alarm id */
char far *HostAmpmName = (char far *)&TermTxtAmpm;  /* Host ampm name */
int HostAmpmId = 20;  /* Host ampm id */
char far *HostApp0Name = (char far *)&TermTxtApp0;  /* Host app0 name */
char HostApp0Id[2] = "L";  /* Host app0 id */
char far *HostApp1Name = (char far *)&TermTxtApp1;  /* Host app1 name */
char HostApp1Id[2] = "M";  /* Host app1 id */
char far *HostApp2Name = (char far *)&TermTxtApp2;  /* Host app2 name */
char HostApp2Id[2] = "N";  /* Host app2 id */
char far *HostApp3Name = (char far *)&TermTxtApp3;  /* Host app3 name */
char HostApp3Id[2] = "O";  /* Host app3 id */
char far *HostApp4Name = (char far *)&TermTxtApp4;  /* Host app4 name */
char HostApp4Id[2] = "P";  /* Host app4 id */
char far *HostApp5Name = (char far *)&TermTxtApp5;  /* Host app5 name */
char HostApp5Id[2] = "Q";  /* Host app5 id */
char far *HostApp6Name = (char far *)&TermTxtApp6;  /* Host app6 name */
char HostApp6Id[2] = "R";  /* Host app6 id */
char far *HostApp7Name = (char far *)&TermTxtApp7;  /* Host app7 name */
char HostApp7Id[2] = "S";  /* Host app7 id */
char far *HostApp8Name = (char far *)&TermTxtApp8;  /* Host app8 name */
char HostApp8Id[2] = "T";  /* Host app8 id */
char far *HostApp9Name = (char far *)&TermTxtApp9;  /* Host app9 name */
char HostApp9Id[2] = "U";  /* Host app9 id */
char far *HostBeepName = (char far *)&TermTxtBeep;  /* Host beep name */
char HostBeepId[2] = "!";  /* Host beep id */
char far *HostBlipName = (char far *)&TermTxtBlip;  /* Host blip name */
char HostBlipId[2] = "\"";  /* Host blip id */
char far *HostCoffName = (char far *)&TermTxtCoff;  /* Host coff name */
char HostCoffId[2] = "(";  /* Host coff id */
char far *HostConName = (char far *)&TermTxtCon;  /* Host con name */
char HostConId[2] = ")";  /* Host con id */
char far *HostCursorName = (char far *)&TermTxtCursor;  /* Host cursor name */
char HostCursorId[2] = "_";  /* Host cursor id */
char far *HostCurxName = (char far *)&TermTxtCurx;  /* Host curx name */
char HostCurxId[2] = "]";  /* Host curx id */
char far *MenuLabel177Ptr = (char far *)&MenuLabel177;  /* Menu label177 pointer */
char TermTxtCaret[2] = "^";  /* Display text for caret */
char far *HostDateName = (char far *)&TermTxtDate;  /* Host date name */
int HostDateId = 0;  /* Host date id */
char far *MenuLabel180Ptr = (char far *)&MenuLabel180;  /* Menu label180 pointer */
char TermTxtCr[2] = "\r";  /* Display text for cr */
char far *HostDayName = (char far *)&TermTxtDay;  /* Host day name */
int HostDayId = 14;  /* Host day id */
char far *HostDowName = (char far *)&TermTxtDow;  /* Host dow name */
char HostDowId[2] = "\t";  /* Host dow id */
char far *HostDoyName = (char far *)&TermTxtDoy;  /* Host doy name */
int HostDoyId = 17;  /* Host doy id */
char far *HostDtwName = (char far *)&TermTxtDtw;  /* Host dtw name */
char HostDtwId[2] = "$";  /* Host dtw id */
char far *HostDwayoffName = (char far *)&TermTxtDwayoff;  /* Host dwayoff name */
char HostDwayoffId[2] = "1";  /* Host dwayoff id */
char far *HostDwayonName = (char far *)&TermTxtDwayon;  /* Host dwayon name */
char HostDwayonId[2] = "0";  /* Host dwayon id */
char far *HostEgwName = (char far *)&TermTxtEgw;  /* Host egw name */
int HostEgwId = 30;  /* Host egw id */
char far *HostEtwName = (char far *)&TermTxtEtw;  /* Host etw name */
int HostEtwId = 31;  /* Host etw id */
char far *MenuLabel189Ptr = (char far *)&MenuLabel189;  /* Menu label189 pointer */
int HostWord2 = 26;  /* Host word 2 */
char far *HostHkeyoffName = (char far *)&TermTxtHkeyoff;  /* Host hkeyoff name */
char HostHkeyoffId[2] = "H";  /* Host hkeyoff id */
char far *HostHkeyonName = (char far *)&TermTxtHkeyon;  /* Host hkeyon name */
char HostHkeyonId[2] = "I";  /* Host hkeyon id */
char far *HostHourName = (char far *)&TermTxtHour;  /* Host hour name */
int HostHourId = 16;  /* Host hour id */
char far *HostMName = (char far *)&TermTxtM;  /* Host m name */
int HostMId = 6;  /* Host m id */
char far *HostMhourName = (char far *)&TermTxtMhour;  /* Host mhour name */
int HostMhourId = 15;  /* Host mhour id */
char far *HostMinName = (char far *)&TermTxtMin;  /* Host minimum name */
int HostMinId = 19;  /* Host minimum id */
char far *HostMkillName = (char far *)&TermTxtMkill;  /* Host mkill name */
char HostMkillId[2] = " ";  /* Host mkill id */
char far *HostMonthName = (char far *)&TermTxtMonth;  /* Host month name */
char HostMonthId[2] = "\014";  /* Host month id */
char far *HostMonthnumName = (char far *)&TermTxtMonthnum;  /* Host monthnum name */
int HostMonthnumId = 18;  /* Host monthnum id */
char far *HostMstatName = (char far *)&TermTxtMstat;  /* Host mstat name */
char HostMstatId[2] = "\010";  /* Host mstat id */
char far *HostMusicName = (char far *)&TermTxtMusic;  /* Host music name */
char HostMusicId[2] = "#";  /* Host music id */
char far *HostPcbName = (char far *)&TermTxtPcb;  /* Host pcb name */
char HostPcbId[2] = "%";  /* Host pcb id */
char far *HostRcbName = (char far *)&TermTxtRcb;  /* Host rcb name */
char HostRcbId[2] = "-";  /* Host rcb id */
char far *HostPhaserName = (char far *)&TermTxtPhaser;  /* Host phaser name */
char HostPhaserId[2] = "e";  /* Host phaser id */
char far *HostResetName = (char far *)&TermTxtReset;  /* Host reset name */
char HostResetId[2] = "c";  /* Host reset id */
char far *HostRestoreName = (char far *)&TermTxtRestore;  /* Host restore name */
char HostRestoreId[2] = "3";  /* Host restore id */
char far *HostRestore0Name = (char far *)&TermTxtRestore0;  /* Host restore0 name */
char HostRestore0Id[2] = ">";  /* Host restore0 id */
char far *HostRestore1Name = (char far *)&TermTxtRestore1;  /* Host restore1 name */
char HostRestore1Id[2] = "?";  /* Host restore1 id */
char far *HostRestore2Name = (char far *)&TermTxtRestore2;  /* Host restore2 name */
char HostRestore2Id[2] = "@";  /* Host restore2 id */
char far *HostRestore3Name = (char far *)&TermTxtRestore3;  /* Host restore3 name */
char HostRestore3Id[2] = "A";  /* Host restore3 id */
char far *HostRestore4Name = (char far *)&TermTxtRestore4;  /* Host restore4 name */
char HostRestore4Id[2] = "B";  /* Host restore4 id */
char far *HostRestore5Name = (char far *)&TermTxtRestore5;  /* Host restore5 name */
char HostRestore5Id[2] = "C";  /* Host restore5 id */
char far *HostRestore6Name = (char far *)&TermTxtRestore6;  /* Host restore6 name */
char HostRestore6Id[2] = "D";  /* Host restore6 id */
char far *HostRestore7Name = (char far *)&TermTxtRestore7;  /* Host restore7 name */
char HostRestore7Id[2] = "E";  /* Host restore7 id */
char far *HostRestore8Name = (char far *)&TermTxtRestore8;  /* Host restore8 name */
char HostRestore8Id[2] = "F";  /* Host restore8 id */
char far *HostRestore9Name = (char far *)&TermTxtRestore9;  /* Host restore9 name */
char HostRestore9Id[2] = "G";  /* Host restore9 id */
char far *HostRestoreallName = (char far *)&TermTxtRestoreall;  /* Host restoreall name */
char HostRestoreallId[2] = "a";  /* Host restoreall id */
char far *HostRevphaserName = (char far *)&TermTxtRevphaser;  /* Host revphaser name */
char HostRevphaserId[2] = "f";  /* Host revphaser id */
char far *HostRipverName = (char far *)&TermTxtRipver;  /* Host ripver name */
int HostRipverId = 2;  /* Host ripver id */
char far *HostRmfName = (char far *)&TermTxtRmf;  /* Host rmf name */
char HostRmfId[2] = "&";  /* Host rmf id */
char far *HostRtwName = (char far *)&TermTxtRtw;  /* Host rtw name */
char HostRtwId[2] = "+";  /* Host rtw id */
char far *HostSaveName = (char far *)&TermTxtSave;  /* Host save name */
char HostSaveId[2] = "2";  /* Host save id */
char far *HostSave0Name = (char far *)&TermTxtSave0;  /* Host save0 name */
char HostSave0Id[2] = "4";  /* Host save0 id */
char far *HostSave1Name = (char far *)&TermTxtSave1;  /* Host save1 name */
char HostSave1Id[2] = "5";  /* Host save1 id */
char far *HostSave2Name = (char far *)&TermTxtSave2;  /* Host save2 name */
char HostSave2Id[2] = "6";  /* Host save2 id */
char far *HostSave3Name = (char far *)&TermTxtSave3;  /* Host save3 name */
char HostSave3Id[2] = "7";  /* Host save3 id */
char far *HostSave4Name = (char far *)&TermTxtSave4;  /* Host save4 name */
char HostSave4Id[2] = "8";  /* Host save4 id */
char far *HostSave5Name = (char far *)&TermTxtSave5;  /* Host save5 name */
char HostSave5Id[2] = "9";  /* Host save5 id */
char far *HostSave6Name = (char far *)&TermTxtSave6;  /* Host save6 name */
char HostSave6Id[2] = ":";  /* Host save6 id */
char far *HostSave7Name = (char far *)&TermTxtSave7;  /* Host save7 name */
char HostSave7Id[2] = ";";  /* Host save7 id */
char far *HostSave8Name = (char far *)&TermTxtSave8;  /* Host save8 name */
char HostSave8Id[2] = "<";  /* Host save8 id */
char far *HostSave9Name = (char far *)&TermTxtSave9;  /* Host save9 name */
char HostSave9Id[2] = "=";  /* Host save9 id */
char far *HostSaveallName = (char far *)&TermTxtSaveall;  /* Host saveall name */
char HostSaveallId[2] = "\140";  /* Host saveall id */
char far *HostSbaroffName = (char far *)&TermTxtSbaroff;  /* Host sbaroff name */
int HostSbaroffId = 29;  /* Host sbaroff id */
char far *HostSbaronName = (char far *)&TermTxtSbaron;  /* Host sbaron name */
int HostSbaronId = 28;  /* Host sbaron id */
char far *HostScbName = (char far *)&TermTxtScb;  /* Host scb name */
char HostScbId[2] = ",";  /* Host scb id */
char far *HostSecName = (char far *)&TermTxtSec;  /* Host seconds name */
int HostSecId = 21;  /* Host seconds id */
char far *HostSmfName = (char far *)&TermTxtSmf;  /* Host smf name */
char HostSmfId[2] = "'";  /* Host smf id */
char far *HostStatbarName = (char far *)&TermTxtStatbar;  /* Host statbar name */
int HostStatbarId = 3;  /* Host statbar id */
char far *HostStwName = (char far *)&TermTxtStw;  /* Host stw name */
char HostStwId[2] = "*";  /* Host stw id */
char far *HostTaboffName = (char far *)&TermTxtTaboff;  /* Host taboff name */
char HostTaboffId[2] = "J";  /* Host taboff id */
char far *HostTabonName = (char far *)&TermTxtTabon;  /* Host tabon name */
char HostTabonId[2] = "K";  /* Host tabon id */
char far *HostTimeName = (char far *)&TermTxtTime;  /* Host time name */
int HostTimeId = 1;  /* Host time id */
char far *HostTimezoneName = (char far *)&TermTxtTimezone;  /* Host timezone name */
char HostTimezoneId[2] = "\033";  /* Host timezone id */
char far *HostTwfontName = (char far *)&TermTxtTwfont;  /* Host twfont name */
char HostTwfontId[2] = "b";  /* Host twfont id */
char far *HostTwhName = (char far *)&TermTxtTwh;  /* Host twh name */
char HostTwhId[2] = "V";  /* Host twh id */
char far *HostTwinName = (char far *)&TermTxtTwin;  /* Host twin name */
char HostTwinId[2] = "\\";  /* Host twin id */
char far *HostTwwName = (char far *)&TermTxtTww;  /* Host tww name */
char HostTwwId[2] = "W";  /* Host tww id */
char far *HostTwx0Name = (char far *)&TermTxtTwx0;  /* Host twx0 name */
char HostTwx0Id[2] = "X";  /* Host twx0 id */
char far *HostTwx1Name = (char far *)&TermTxtTwx1;  /* Host twx1 name */
char HostTwx1Id[2] = "Z";  /* Host twx1 id */
char far *HostTwy0Name = (char far *)&TermTxtTwy0;  /* Host twy0 name */
char HostTwy0Id[2] = "Y";  /* Host twy0 id */
char far *HostTwy1Name = (char far *)&TermTxtTwy1;  /* Host twy1 name */
char HostTwy1Id[2] = "[";  /* Host twy1 id */
char far *HostVt102OffName = (char far *)&TermTxtVt102Off;  /* Host vt102 off name */
char HostVt102OffId[2] = "/";  /* Host vt102 off id */
char far *HostVt102OnName = (char far *)&TermTxtVt102On;  /* Host vt102 on name */
char HostVt102OnId[2] = ".";  /* Host vt102 on id */
char far *HostWdayName = (char far *)&TermTxtWday;  /* Host wday name */
int HostWdayId = 23;  /* Host wday id */
char far *HostWoyName = (char far *)&TermTxtWoy;  /* Host woy name */
int HostWoyId = 22;  /* Host woy id */
char far *HostWoymName = (char far *)&TermTxtWoym;  /* Host woym name */
int HostWoymId = 24;  /* Host woym id */
char far *HostXName = (char far *)&TermTxtX;  /* Host x name */
int HostXId = 4;  /* Host x id */
char far *HostXyName = (char far *)&TermTxtXy;  /* Host xy name */
char HostXyId[2] = "\n";  /* Host xy id */
char far *HostXymName = (char far *)&TermTxtXym;  /* Host xym name */
char HostXymId[2] = "\007";  /* Host xym id */
char far *HostYName = (char far *)&TermTxtY;  /* Host y name */
int HostYId = 5;  /* Host y id */
char far *HostYearName = (char far *)&TermTxtYear;  /* Host year name */
int HostYearId = 25;  /* Host year id */
unsigned char HostNameEnd = 0;  /* Shared by ExpandVar and ShowVariables */
unsigned char VarListEnd = 0;  /* Shared by ListVariables and ShowVariables */
unsigned char SpecialKey = 0;  /* Used by KeyDel and KeyEscL */
/* Menu numbers belong to the preceding action. */
typedef struct {
    int menu, item;  /* Menu, Item */
    unsigned scan, shift;  /* Scan code, Shift */
} KeyLink;

enum { CTRL_KEY = 4, ALT_KEY = 8 };

int KeyUpKey = 72;                          /* up arrow */
int KeyTableState = 0;  /* Key table state */
char far *KeyHandlers = (char far *)KeyUp;  /* Shared by MenuHelp and Terminal */
int KeyUpFlags = -1;  /* Referenced by MenuHelp */
int MenuHelpTable[3] = {  /* Referenced by MenuHelp */
    -1,80,0};
char far *KeyDownAction = (char far *)KeyDown;  /* Key down action */
KeyLink KeyDownFlags         = { -1, -1,  75, 0 };  /* Key down flags */
char far *KeyLeftAction = (char far *)KeyLeft;  /* Key left action */
KeyLink KeyLeftFlags         = { -1, -1,  77, 0 };  /* Key left flags */
char far *KeyRightAction = (char far *)KeyRight;  /* Key right action */
KeyLink KeyRightFlags        = { -1, -1,  83, 0 };  /* Key right flags */
char far *SendAsciiAction = (char far *)SendAscii;  /* Send ASCII action */
KeyLink SendAsciiFlags       = { -1, -1,  71, 0 };  /* Send ASCII flags */
char far *KeyHomeAction = (char far *)KeyHome;  /* Key home action */
KeyLink KeyHomeFlags         = { -1, -1,  79, 0 };  /* Key home flags */
char far *KeyEndAction = (char far *)KeyEnd;  /* Key end action */
KeyLink KeyEndFlags          = { -1, -1, 119, CTRL_KEY };  /* Key end flags */
char far *KeyInsAction = (char far *)KeyIns;  /* Key insert action */
KeyLink KeyInsFlags          = { -1, -1,  50, CTRL_KEY | ALT_KEY };  /* Key insert flags */
char far *MouseFieldsAction = (char far *)MouseFields;  /* Mouse fields action */
KeyLink MouseFieldsFlags     = { -1, -1,  28, CTRL_KEY };  /* Mouse fields flags */
char far *ToggleRipAction = (char far *)ToggleRip;  /* Toggle RIP action */
KeyLink ToggleRipFlags       = { -1, -1,  14, CTRL_KEY };  /* Toggle RIP flags */
char far *ToggleAnsiAction = (char far *)ToggleAnsi;  /* Toggle ANSI action */
KeyLink ToggleAnsiFlags      = { -1, -1,  59, 0 };  /* Toggle ANSI flags */
char far *KeyDelAction = (char far *)KeyDel;  /* Key del action */
KeyLink KeyDelFlags          = { -1, -1,  60, 0 };  /* Key del flags */
char far *KeyPgUpAction = (char far *)KeyPgUp;  /* Key pg up action */
KeyLink KeyPgUpFlags         = { -1, -1,  61, 0 };  /* Key pg up flags */
char far *KeyPgDnAction = (char far *)KeyPgDn;  /* Key pg dn action */
KeyLink KeyPgDnFlags         = { -1, -1,  62, 0 };  /* Key pg dn flags */
char far *KeyEscPAction = (char far *)KeyEscP;  /* Key escape p action */
KeyLink KeyEscPFlags         = { -1, -1,  63, 0 };  /* Key escape p flags */
char far *KeyEscQAction = (char far *)KeyEscQ;  /* Key escape q action */
KeyLink KeyEscQFlags         = { -1, -1,  64, 0 };  /* Key escape q flags */
char far *KeyEscRAction = (char far *)KeyEscR;  /* Key escape r action */
KeyLink KeyEscRFlags         = { -1, -1,  65, 0 };  /* Key escape r flags */
char far *KeyEscSAction = (char far *)KeyEscS;  /* Key escape s action */
KeyLink KeyEscSFlags         = { -1, -1,  66, 0 };  /* Key escape s flags */
char far *KeyEscTAction = (char far *)KeyEscT;  /* Key escape t action */
KeyLink KeyEscTFlags         = { -1, -1,  67, 0 };  /* Key escape t flags */
char far *KeyEscUAction = (char far *)KeyEscU;  /* Key escape u action */
KeyLink KeyEscUFlags         = { -1, -1,  68, 0 };  /* Key escape u flags */
char far *KeyMenuAction = (char far *)KeyMenu;  /* Key menu action */
KeyLink KeyMenuFlags         = { -1, -1,  84, 0 };  /* Key menu flags */
char far *HelpIndexAction = (char far *)HelpIndex;  /* Help index action */
KeyLink HelpIndexFlags       = { -1, -1,  93, 0 };  /* Help index flags */
char far *KeyMenuBarAction = (char far *)KeyMenuBar;  /* Key menu bar action */
KeyLink KeyMenuBarFlags      = { -1, -1,  73, 0 };  /* Key menu bar flags */
char far *KeyUploadAction = (char far *)KeyUpload;  /* Key upload action */
KeyLink KeyUploadFlags       = { -1, -1,  81, 0 };  /* Key upload flags */
char far *KeyDownloadAction = (char far *)KeyDownload;  /* Key download action */
KeyLink KeyDownloadFlags     = { -1, -1,  82, 0 };  /* Key download flags */
char far *KeyEscLAction = (char far *)KeyEscL;  /* Key escape l action */
KeyLink KeyEscLFlags         = { -1, -1, 103, CTRL_KEY };  /* Key escape l flags */
char far *HistoryInfoAction = (char far *)HistoryInfo;  /* History info action */
KeyLink HistoryInfoFlags     = { -1, -1, 113, CTRL_KEY | ALT_KEY };  /* History info flags */
char far *PortStatusAction = (char far *)PortStatus;  /* Port status action */
KeyLink PortStatusFlags      = { -1, -1, 108, ALT_KEY };  /* Port status flags */
char far *AboutBoxAction = (char far *)AboutBox;  /* About box action */
KeyLink AboutBoxFlags        = {  0,  0, 113, ALT_KEY };  /* About box flags */
char far *MemoryInfoAction = (char far *)MemoryInfo;  /* Memory info action */
KeyLink MemoryInfoFlags      = {  0,  1,  59, 0 };  /* Memory info flags */
char far *HelpIndexAction2 = (char far *)HelpIndex;  /* Help index action 2 */
KeyLink HelpIndexFlags2      = {  0,  3,  94, CTRL_KEY };  /* Help index flags 2 */
char far *PickHelpAction = (char far *)PickHelp;  /* Pick help action */
KeyLink PickHelpFlags        = {  0,  4,  38, ALT_KEY };  /* Pick help flags */
char far *CaptureAction = (char far *)Capture;  /* Capture action */
KeyLink CaptureFlags         = {  0,  6,  36, ALT_KEY };  /* Capture flags */
char far *DosShellAction = (char far *)DosShell;  /* DOS shell action */
KeyLink DosShellFlags        = {  0,  7,  45, ALT_KEY };  /* DOS shell flags */
char far *AskExitAction = (char far *)AskExit;  /* Ask exit action */
KeyLink AskExitFlags         = {  0,  9,  57, ALT_KEY };  /* Ask exit flags */
char far *ToggleStatusAction = (char far *)ToggleStatus;  /* Toggle status action */
KeyLink ToggleStatusFlags    = {  1,  0,   0, 0 };  /* Toggle status flags */
char far *ToggleLockAction = (char far *)ToggleLock;  /* Toggle lock action */
KeyLink ToggleLockFlags      = {  1,  1, 131, ALT_KEY };  /* Toggle lock flags */
char far *ToggleDoorwayAction = (char far *)ToggleDoorway;  /* Toggle doorway action */
KeyLink ToggleDoorwayFlags   = {  1,  2,  25, ALT_KEY };  /* Toggle doorway flags */
char far *TogglePrinterAction = (char far *)TogglePrinter;  /* Toggle printer action */
KeyLink TogglePrinterFlags   = {  1,  3,  34, ALT_KEY };  /* Toggle printer flags */
char far *ClearTerminalAction = (char far *)ClearTerminal;  /* Clear terminal action */
KeyLink ClearTerminalFlags   = {  1,  5,  20, ALT_KEY };  /* Clear terminal flags */
char far *ResetTextAction = (char far *)ResetText;  /* Reset text action */
KeyLink ResetTextFlags       = {  1,  6,  19, ALT_KEY };  /* Reset text flags */
char far *ResetTerminalAction = (char far *)ResetTerminal;  /* Reset terminal action */
KeyLink ResetTerminalFlags   = {  1,  7,  48, ALT_KEY };  /* Reset terminal flags */
char far *ViewHistoryAction = (char far *)ViewHistory;  /* View history action */
KeyLink ViewHistoryFlags     = {  1,  9,  37, ALT_KEY };  /* View history flags */
char far *MacroDialogAction = (char far *)MacroDialog;  /* Macro dialog action */
KeyLink MacroDialogFlags     = {  1, 10,  49, ALT_KEY };  /* Macro dialog flags */
char far *FontMenuAction = (char far *)FontMenu;  /* Font menu action */
KeyLink FontMenuFlags        = {  1, 11,  32, ALT_KEY };  /* Font menu flags */
char far *PhoneBookAction = (char far *)PhoneBook;  /* Phone book action */
KeyLink PhoneBookFlags       = {  2,  0,  50, ALT_KEY };  /* Phone book flags */
char far *ManualDialAction = (char far *)ManualDial;  /* Manual dial action */
KeyLink ManualDialFlags      = {  2,  1,  35, ALT_KEY };  /* Manual dial flags */
char far *HangUpAction = (char far *)HangUp;  /* Hang up action */
KeyLink HangUpFlags          = {  2,  2,  16, ALT_KEY };  /* Hang up flags */
char far *EditPortsAction = (char far *)EditPorts;  /* Edit ports action */
KeyLink EditPortsFlags       = {  2,  7, 111, ALT_KEY };  /* Edit ports flags */
char far *PortAddressAction = (char far *)PortAddress;  /* Port address action */
KeyLink PortAddressFlags     = {  2,  8,  23, ALT_KEY };  /* Port address flags */
char far *InitModemAction = (char far *)InitModem;  /* Initialize modem action */
KeyLink InitModemFlags       = {  2,  4,  30, ALT_KEY };  /* Initialize modem flags */
char far *InitAnswerAction = (char far *)InitAnswer;  /* Initialize answer action */
KeyLink InitAnswerFlags      = {  2,  5,  81, 0 };  /* Initialize answer flags */
char far *DownloadAction = (char far *)Download;  /* Download action */
KeyLink DownloadFlags        = {  3,  0,  73, 0 };  /* Download flags */
char far *UploadAction = (char far *)Upload;  /* Upload action */
KeyLink UploadFlags          = {  3,  1, 110, ALT_KEY };  /* Upload flags */
char far *EditDelaysAction = (char far *)EditDelays;  /* Edit delays action */
KeyLink EditDelaysFlags      = {  3,  3, 107, ALT_KEY };  /* Edit delays flags */
char far *DefineVariableAction = (char far *)DefineVariable;  /* Define variable action */
KeyLink DefineVariableFlags  = {  4,  0,  97, CTRL_KEY };  /* Define variable flags */
char far *ListVariablesAction = (char far *)ListVariables;  /* List variables action */
KeyLink ListVariablesFlags   = {  4,  2,  98, CTRL_KEY };  /* List variables flags */
char far *ShowVariablesAction = (char far *)ShowVariables;  /* Show variables action */
KeyLink ShowVariablesFlags   = {  4,  3, 102, CTRL_KEY };  /* Show variables flags */
char far *EditAppsAction = (char far *)EditApps;  /* Edit apps action */
KeyLink EditAppsFlags        = {  6,  0,  46, ALT_KEY };  /* Edit apps flags */
char far *RunAppMenuAction = (char far *)RunAppMenu;  /* Run app menu action */
KeyLink RunAppMenuFlags      = {  6,  1,  24, ALT_KEY };  /* Run app menu flags */
char far *EditModemAction = (char far *)EditModem;  /* Edit modem action */
KeyLink EditModemFlags       = {  5,  0,  18, ALT_KEY };  /* Edit modem flags */
char far *EditOptionsAction = (char far *)EditOptions;  /* Edit options action */
KeyLink EditOptionsFlags     = {  5,  1,  22, ALT_KEY };  /* Edit options flags */
char far *EditPrefixesAction = (char far *)EditPrefixes;  /* Edit prefixes action */
KeyLink EditPrefixesFlags    = {  5,  2,  31, ALT_KEY };  /* Edit prefixes flags */
char far *WriteSetupAction = (char far *)WriteSetup;  /* Write setup action */
int WriteSetupFlags[2] = {  /* Write setup flags */
    5,4};
unsigned char ButtonFocus = 0;  /* Used by FocusOff and FocusOn */
unsigned char FocusShown = 0;  /* Used by FocusRect and FocusOff */
int ClipWidth = 0;  /* Used by DrawButton and CopyImage */
int ClipHeight = 0;  /* Used by DrawButton and CopyImage */
unsigned char RipDisabled = 1;  /* Used by DoEscape and ResetScreen */
unsigned char HelpMode = 0;  /* Shared by KeyMenuBar and PickHelp */
int MacroList = 0;  /* Used by AddMacro and ClearMacros */
char MacroCountHi[6] = {0};  /* Referenced by MacroHome */
char MacroHead[4] = {0};  /* Used by FindMacro and EditMarked */
char MacroTail[4] = {0};  /* Used by MacroEnd and MacroPageDown */
unsigned char VarFlag4 = 1;  /* Used by LoadConfig and LoadModem */
int GraphClick = 0;  /* Used by MouseAction and ResetScreen */
int GraphClickSeg = 0;  /* Referenced by ResetScreen */
int TextClick = 0;  /* Used by MouseAction and ResetScreen */
int TextClickSeg = 0;  /* Referenced by ResetScreen */
unsigned char InTextWindow = 0;  /* Shared by MouseAction and ExpandVar */
unsigned char FirstuseFlag = 0;  /* Shared by FirstSetup and OpenDirectory */
unsigned char ActiveCharset = 0;  /* Used by ResetScreen and DrawChar */
unsigned char CharsetG0 = 0;  /* Used by DoEscape and ResetScreen */
/* G1 selector and US ASCII */
char CharsetG1[129] =  /* Referenced by DrawChar */
    "\000\000\001\002\003\004\005\006\007\b\t\n\013\014\r\016\017\020"
    "\021\022\023\024\025\026\027\030\031\032\033\034\035\036\037 !\""
    "#$%&'()*+,-./0123456789:;<=>?@ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_\140a"
    "bcdefghijklmnopqrstuvwxyz{|}~\177";
/* UK, pound sign in place of # */
char LineChars[128] =  /* Referenced by DrawChar */
    "\000\001\002\003\004\005\006\007\b\t\n\013\014\r\016\017\020\021"
    "\022\023\024\025\026\027\030\031\032\033\034\035\036\037 !\"\234"
    "$%&'()*+,-./0123456789:;<=>?@ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_\140ab"
    "cdefghijklmnopqrstuvwxyz{|}~\177";
/* VT line drawing in the PC font */
char AltChars[128] =  /* Referenced by DrawChar */
    "\000\001\002\003\004\005\006\007\b\t\n\013\014\r\016\017\020\021"
    "\022\023\024\025\026\027\030\031\032\033\034\035\036\037 !\"#$%&"
    "'()*+,-./0123456789:;<=>?@ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_\004"
    "\333\032\036\033\030\370\361\031\027\331\277\332\300\305\304\304"
    "\304\304\304\303\264\301\302\263\363\362\024\367\234\372 ";
int AnsiDisabled = 0;  /* Shared by ToggleAnsi and TermChar */
char EntryPath[13] = {0};  /* Shared by GetEntry and PutEntry */
char EntryName[25] = {0};  /* Shared by GetEntry and PutEntry */
char EntryPhone[25] = {0};  /* Shared by GetEntry and PutEntry */
int XferwinValue5 = 0;  /* Used by AutoZmodem and Download */
char AppExtension[4] = {0};  /* Used by EditApps and InitTerminal */
char AppTemplate[56] = {0};  /* Shared by EditApps and RunExtension */
char MouseDelay[4] = {0};  /* Used by PollMouse and PlayRip */
int CaretState = 0;  /* Used by BlinkCaret and HideCaret */
char CaretImage[4] = {0};  /* Used by BlinkCaret and HideCaret */
typedef unsigned char PixelMask;

PixelMask LeftMasks[9] = {  /* Referenced by DrawChar */
    0xfe, 0x7f, 0x3f, 0x1f, 0x0f, 0x07, 0x03, 0x01, 0
};
PixelMask RightMasks[9] = {  /* Referenced by DrawChar */
    0, 0, 0x80, 0xc0, 0xe0, 0xf0, 0xf8, 0xfc, 0xff
};
char far *FontNames = (char far *)&TermTxt1NormalFont80X43;  /* Referenced by FontMenu */
char far *Term2MicroansiFont91X4Ptr = (char far *)&TermTxt2MicroansiFont91X4;  /* Term2 microansi font91 x4 pointer */
char far *Term3NormalFont80X25Ptr = (char far *)&TermTxt3NormalFont80X25;  /* Term3 normal font80 x25 pointer */
char far *Term4MicroansiFont91X2Ptr = (char far *)&TermTxt4MicroansiFont91X2;  /* Term4 microansi font91 x2 pointer */
char far *Term5NormalFont40X25Ptr = (char far *)&TermTxt5NormalFont40X25;  /* Term5 normal font40 x25 pointer */
char far *Term6ExitPtr = (char far *)&TermTxt6Exit;  /* Term6 exit pointer */
int RunProgramValue = -1;  /* Referenced by RunProgram */
int WrapActive = 0;  /* Shared by MeasureFace and ResetMargins */
int WrapY = -1;  /* Shared by MeasureFace and WrapText */
int WrapLeft = -1;  /* Used by MeasureFace and ResetMargins */
int WrapTop = -1;  /* Shared by MeasureFace and ResetMargins */
int WrapRight = -1;  /* Shared by MeasureFace and ResetMargins */
int WrapBottom = -1;  /* Shared by MeasureFace and ResetMargins */
int WrapWidth = -1;  /* Shared by MeasureFace and WrapText */
int WrapHeight[2] = {  /* Referenced by MeasureFace */
    -1,-1};
int WrapRows = -1;  /* Referenced by MeasureFace */
int WrapCharWidth = -1;  /* Referenced by MeasureFace */
int WrapCharHeight = -1;  /* Shared by MeasureFace and WrapText */
int ShowAbout = 0;  /* Shared by LoadConfig and Terminal */
int PcxX = 0;  /* Referenced by PaintPcx */
int PcxY = 0;  /* Referenced by PaintPcx */
int PcxOffset = 0;  /* Referenced by PaintPcx */
int TitleShown = 0;  /* Shared by ShowTitle and WaitTitle */
int PrintEcho = 0;  /* Used by DoEscape and EchoPrinter */
int PrintRemaining = -1;  /* Used by DoEscape and EchoPrinter */
int ExtendedCode = 0;  /* Shared by Terminal and TermChar */
int PhoneEdValue = 0;  /* Used by AskExit and CloseTerminal */
int SavePending = 0;  /* Used by LoadConfig and GetModem */
char far *MenuLabel264Ptr = (char far *)&MenuLabel264;  /* Shared by EditModem and EditEntry */
char far *MenuLabel265Ptr = (char far *)&MenuLabel265;  /* Menu label265 pointer */
char far *MenuLabel266Ptr = (char far *)&MenuLabel266;  /* Menu label266 pointer */
char far *MenuLabel267Ptr = (char far *)&MenuLabel267;  /* Menu label267 pointer */
char far *TermCom1Ptr = (char far *)&TermTxtCom1;  /* Shared by EditModem and EditEntry */
char far *TermCom2Ptr = (char far *)&TermTxtCom2;  /* Term com2 pointer */
char far *TermCom3Ptr = (char far *)&TermTxtCom3;  /* Term com3 pointer */
char far *TermCom4Ptr = (char far *)&TermTxtCom4;  /* Term com4 pointer */
char far *TermExit2Ptr = (char far *)&TermTxtExit2;  /* Term exit2 pointer */
char far *TermHelp2Ptr = (char far *)&TermTxtHelp2;  /* Term help2 pointer */
char far *MenuLabel274Ptr = (char far *)&MenuLabel274;  /* Used by EditModem and GetModem */
char far *MenuLabel275Ptr = (char far *)&MenuLabel275;  /* Shared by GetModem and GetEntry */
char far *MenuLabel276Ptr = (char far *)&MenuLabel276;  /* Shared by GetModem and GetEntry */
char far *MenuLabel277Ptr = (char far *)&MenuLabel277;  /* Shared by GetModem and GetEntry */
char far *MenuLabel278Ptr = (char far *)&MenuLabel278;  /* Shared by GetModem and GetEntry */
char far *MenuLabel279Ptr = (char far *)&MenuLabel279;  /* Shared by GetModem and GetEntry */
char far *MenuLabel280Ptr = (char far *)&MenuLabel280;  /* Shared by GetModem and GetEntry */
char far *MenuLabel281Ptr = (char far *)&MenuLabel281;  /* Shared by GetModem and GetEntry */
char far *MenuLabel282Ptr = (char far *)&MenuLabel282;  /* Shared by GetModem and GetEntry */
char far *Term300BaudPtr = (char far *)&TermTxt300Baud;  /* Shared by EditModem and EditEntry */
char far *Term1200BaudPtr = (char far *)&TermTxt1200Baud;  /* Term1200 baud pointer */
char far *Term2400BaudPtr = (char far *)&TermTxt2400Baud;  /* Term2400 baud pointer */
char far *Term4800BaudPtr = (char far *)&TermTxt4800Baud;  /* Term4800 baud pointer */
char far *Term9600BaudPtr = (char far *)&TermTxt9600Baud;  /* Term9600 baud pointer */
char far *Term19200BaudPtr = (char far *)&TermTxt19200Baud;  /* Term19200 baud pointer */
char far *Term38400BaudPtr = (char far *)&TermTxt38400Baud;  /* Term38400 baud pointer */
char far *Term57600BaudPtr = (char far *)&TermTxt57600Baud;  /* Term57600 baud pointer */
char far *Term115200BaudPtr = (char far *)&TermTxt115200Baud;  /* Term115200 baud pointer */
char far *TermExit2Ptr2 = (char far *)&TermTxtExit2;  /* Term exit2 pointer 2 */
char far *TermHelp2Ptr2 = (char far *)&TermTxtHelp2;  /* Term help2 pointer 2 */
char far *MenuLabel292Ptr = (char far *)&MenuLabel292;  /* Used by EditModem and GetModem */
char far *MenuLabel293Ptr = (char far *)&MenuLabel293;  /* Shared by GetModem and GetEntry */
char far *Term8BitsPtr = (char far *)&TermTxt8Bits;  /* Shared by EditModem and EditEntry */
char far *Term7BitsPtr = (char far *)&TermTxt7Bits;  /* Term7 bits pointer */
char far *TermExit2Ptr3 = (char far *)&TermTxtExit2;  /* Term exit2 pointer 3 */
char far *TermHelp2Ptr3 = (char far *)&TermTxtHelp2;  /* Term help2 pointer 3 */
char far *MenuLabel296Ptr = (char far *)&MenuLabel296;  /* Used by EditModem and GetModem */
char far *MenuLabel297Ptr = (char far *)&MenuLabel297;  /* Menu label297 pointer */
char far *MenuLabel298Ptr = (char far *)&MenuLabel298;  /* Menu label298 pointer */
char far *TermNoParityPtr = (char far *)&TermTxtNoParity;  /* Shared by EditModem and EditEntry */
char far *TermOddParityPtr = (char far *)&TermTxtOddParity;  /* Term odd parity pointer */
char far *TermEvenParityPtr = (char far *)&TermTxtEvenParity;  /* Term even parity pointer */
char far *TermExit3Ptr = (char far *)&TermTxtExit3;  /* Term exit3 pointer */
char far *TermHelp2Ptr4 = (char far *)&TermTxtHelp2;  /* Term help2 pointer 4 */
char far *MenuLabel264Ptr2 = (char far *)&MenuLabel264;  /* Used by EditModem and GetModem */
char far *MenuLabel265Ptr2 = (char far *)&MenuLabel265;  /* Shared by GetModem and GetEntry */
char far *Term1BitPtr = (char far *)&TermTxt1Bit;  /* Shared by EditModem and EditEntry */
char far *Term2BitsPtr = (char far *)&TermTxt2Bits;  /* Term2 bits pointer */
char far *TermExit2Ptr4 = (char far *)&TermTxtExit2;  /* Term exit2 pointer 4 */
char far *TermHelp2Ptr5 = (char far *)&TermTxtHelp2;  /* Term help2 pointer 5 */
char far *MenuLabel305Ptr = (char far *)&MenuLabel305;  /* Shared by EditEntry and GetEntry */
char far *MenuLabel264Ptr3 = (char far *)&MenuLabel264;  /* Menu label264 pointer 3 */
char far *MenuLabel265Ptr3 = (char far *)&MenuLabel265;  /* Menu label265 pointer 3 */
char far *MenuLabel266Ptr2 = (char far *)&MenuLabel266;  /* Menu label266 pointer 2 */
char far *TermDefaultPtr = (char far *)&TermTxtDefault;  /* Referenced by EditEntry */
char far *TermPrefix1Ptr = (char far *)&TermTxtPrefix1;  /* Term prefix1 pointer */
char far *TermPrefix2Ptr = (char far *)&TermTxtPrefix2;  /* Term prefix2 pointer */
char far *TermPrefix3Ptr = (char far *)&TermTxtPrefix3;  /* Term prefix3 pointer */
char far *TermExit2Ptr5 = (char far *)&TermTxtExit2;  /* Term exit2 pointer 5 */
char far *TermHelp2Ptr6 = (char far *)&TermTxtHelp2;  /* Term help2 pointer 6 */
char far *MenuLabel305Ptr2 = (char far *)&MenuLabel305;  /* Shared by EditEntry and GetEntry */
char far *MenuLabel264Ptr4 = (char far *)&MenuLabel264;  /* Menu label264 pointer 4 */
char far *MenuLabel265Ptr4 = (char far *)&MenuLabel265;  /* Menu label265 pointer 4 */
char far *MenuLabel266Ptr3 = (char far *)&MenuLabel266;  /* Menu label266 pointer 3 */
char far *TermDefaultPtr2 = (char far *)&TermTxtDefault;  /* Referenced by EditEntry */
char far *TermSuffixPtr = (char far *)&TermTxtSuffix;  /* Term suffix pointer */
char far *TermSuffixBPtr = (char far *)&TermTxtSuffixB;  /* Term suffix b pointer */
char far *TermSuffixCPtr = (char far *)&TermTxtSuffixC;  /* Term suffix c pointer */
char far *TermExit2Ptr6 = (char far *)&TermTxtExit2;  /* Term exit2 pointer 6 */
char far *TermHelp2Ptr7 = (char far *)&TermTxtHelp2;  /* Term help2 pointer 7 */
int TransferValue = 0;  /* Used by InitAnswer and InitModem */
int ViewLeft = 0;                           /* graphics clipping rectangle */
int ViewTop = 0;  /* Used by SendAsciiFile and ClearTerminal */
int ViewRight = 639;  /* Used by SendAsciiFile and ClearTerminal */
int ViewBottom = 349;  /* Used by SendAsciiFile and ClearTerminal */
char WindowLabel15[7] = "1.54.00";  /* Window label 15 */
unsigned char WindowLabel16 = 0;  /* Window label 16 */
char SpecHome[2] = "H";  /* Spec home */
char SpecEraseEol[2] = ">";  /* Spec erase end of line */
char SpecEraseView[2] = "E";  /* Spec erase view */
char SpecEraseText[2] = "e";  /* Spec erase text */
int SpecColor = 12899;  /* Spec color */
char SpecEnd[2] = "#";  /* Spec end */
char SpecBorder[4] = "b2#";  /* Spec border */
char SpecMove[6] = "m2#2#";  /* Spec move */
char SpecGoto[6] = "g2#2#";  /* Spec goto */
char SpecText[4] = "T++";  /* Spec text */
char SpecFontStyle[12] = "Y2#2#2#1#1#";  /* Spec font style */
char SpecTextStyle[10] = "y2#2#2#2#";  /* Spec text style */
char SpecWindow[14] = "w2#2#2#2#1#1#";  /* Spec window */
char SpecViewport[10] = "v2#2#2#2#";  /* Spec viewport */
char SpecLine[10] = "L2#2#2#2#";  /* Spec line */
char SpecRectangle[10] = "R2#2#2#2#";  /* Spec rectangle */
char SpecCircle[8] = "C2#2#2#";  /* Spec circle */
char SpecArc[12] = "A2#2#2#2#2#";  /* Spec ARC */
char SpecOval[14] = "O2#2#2#2#2#2#";  /* Spec oval */
char SpecPolygon[11] = "P2#2#2#+2#";  /* Spec polygon */
char SpecBar[10] = "B2#2#2#2#";  /* Spec bar */
char SpecFlood[8] = "F2#2#2#";  /* Spec flood */
char SpecWriteMode[4] = "W1#";  /* Spec write mode */
char SpecEllipse[10] = "o2#2#2#2#";  /* Spec ellipse */
char SpecFill[6] = "S2#2#";  /* Spec fill */
char SpecFillPattern[20] = "s2#2#2#2#2#2#2#2#2#";  /* Spec fill pattern */
char SpecFilledPolygon[11] = "p2#2#2#+2#";  /* Spec filled polygon */
char SpecLineStyle[8] = "=2#4#2#";  /* Spec line style */
char SpecDraw[14] = "D2#2#2#2#2#2#";  /* Spec draw */
char SpecPixel[6] = "X2#2#";  /* Spec pixel */
char SpecPalette[34] = "Q2#2#2#2#2#2#2#2#2#2#2#2#2#2#2#2#";  /* Spec palette */
char SpecTextAt[8] = "@2#2#++";  /* Spec text at */
char SpecArcBox[17] = "1A2#2#2#2#2#2#2#";  /* Spec ARC box */
char SpecOvalBox[11] = "1O2#2#2#2#";  /* Spec oval box */
char SpecIcon[17] = "1I2#2#2#1#1#1#++";  /* Spec icon */
char SpecMouse[23] = "1M2#2#2#2#2#1#1#4#1#++";  /* Spec mouse */
char SpecRegion[14] = "1N2#2#5#5#+5#";  /* Spec region */
char SpecScroll[7] = "1S4#4#";  /* Spec scroll */
char SpecCopy[13] = "1C2#2#2#2#1#";  /* Spec copy */
char SpecPaste[11] = "1P2#2#2#1#";  /* Spec paste */
char SpecWriteIcon[7] = "1W1#++";  /* Spec write icon */
char SpecKillFields[3] = "1K";  /* Spec kill fields */
char SpecBeginText[15] = "1T2#2#2#2#1#1#";  /* Spec begin text */
char SpecEndText[3] = "1E";  /* Spec end text */
char SpecRegionText[7] = "1t1#++";  /* Spec region text */
char SpecReset[2] = "*";  /* Spec reset */
char SpecNoOp[2] = "x";  /* Spec no op */
char SpecButtonStyle[37] = "1B2#2#2#4#2#2#2#2#2#2#2#2#2#2#2#2#2#";  /* Spec button style */
char SpecBezier[20] = "Z2#2#2#2#2#2#2#2#2#";  /* Spec bezier */
char SpecOvalArc[14] = "V2#2#2#2#2#2#";  /* Spec oval ARC */
char SpecPie[12] = "I2#2#2#2#2#";  /* Spec pie */
char SpecEllipsePie[14] = "i2#2#2#2#2#2#";  /* Spec ellipse pie */
char SpecButton[19] = "1U2#2#2#2#2#1#1#++";  /* Spec button */
char SpecDefine[9] = "1D3#2#++";  /* Spec define */
char SpecQuery[9] = "1\0331#3#++";  /* Spec query */
char SpecGraphics[15] = "1G2#2#2#2#2#2#";  /* Spec graphics */
char SpecReadScene[13] = "1R2#2#2#2#++";  /* Spec read scene */
char SpecFileQuery[9] = "1F2#4#++";  /* Spec file query */
char SpecPaletteSlot[6] = "\1412#2#";  /* Spec palette slot */
char SpecTransfer[13] = "9\0331#1#2#4#++";  /* Spec transfer */
char SpecHostTransfer[13] = "0\0331#1#2#4#++";  /* Spec host transfer */
char SpecPolyline[11] = "l2#2#2#+2#";  /* Spec polyline */
char TermTxtPromptRiptermPG[23] = "PROMPT=[RIPterm] $p$g ";  /* Display text for prompt ripterm pg */
char TermTxtAboutRiptermAltF5[23] = "About RIPterm  ~alt-F5";  /* Display text for about ripterm alt f5 */
char TermTxtSystemInfoAltF10[23] = "System Info   ~alt-F10";  /* Display text for system info alt f10 */
char TermTxtHelpSystemF1[23] = "Help System        ~F1";  /* Display text for help system f1 */
char TermTxtHelpOnMenusCtrlF1[23] = "Help on Menus ~ctrl-F1";  /* Display text for help on menus ctrl f1 */
char TermTxtOpenLogFileAltL[23] = "Open Log file   ~alt-L";  /* Display text for open log file alt l */
char TermTxtJumpDosAltJ[23] = "Jump to DOS     ~alt-J";  /* Display text for jump DOS alt j */
char MenuLabel86[21] = "Exit            ~alt-";  /* Menu label 86 */
char TermTxtX[2] = "X";  /* Display text for x */
char TermTxtStatusLineAltSpace[30] = "Status Line        ~alt-SPACE";  /* Display text for status line alt space */
char TermTxtButtonHotKeysScrol[30] = "Button Hot-keys       ~SCROLL";  /* Display text for button hot keys scrol */
char TermTxtDoorwayModeAlt[30] = "Doorway Mode           ~alt-=";  /* Display text for doorway mode alt */
char TermTxtPrinterLogAltP[30] = "Printer Log            ~alt-P";  /* Display text for printer log alt p */
char TermTxtClearGraphicsWindo[30] = "Clear GRAPHICS Window  ~alt-G";  /* Display text for clear graphics windo */
char TermTxtClearTextWindowAlt[30] = "Clear the Text Window  ~alt-T";  /* Display text for clear text window alt */
char TermTxtResetAllWindowsAlt[30] = "RESET all Windows      ~alt-R";  /* Display text for reset all windows alt */
char TermTxtViewScrollbackAltB[30] = "View Scrollback        ~alt-B";  /* Display text for view scrollback alt b */
char TermTxtKeystrokeMacrosAlt[30] = "Keystroke Macros       ~alt-K";  /* Display text for keystroke macros alt */
char TermTxtSystemFontAltN[30] = "System Font            ~alt-N";  /* Display text for system font alt n */
char TermTxtDialingDirectoryAl[26] = "Dialing directory  ~alt-D";  /* Display text for dialing directory al */
char MenuLabel99[24] = "Manual dialing     ~alt-";  /* Menu label 99 */
char TermTxtM[2] = "M";  /* Display text for m */
char TermTxtHangupModemAltH[26] = "Hangup the Modem   ~alt-H";  /* Display text for hangup modem alt h */
char TermTxtInitializeModemAlt[26] = "Initialize Modem   ~alt-I";  /* Display text for initialize modem alt */
char TermTxtModemAutoAnswerAlt[26] = "Modem Auto-Answer  ~alt-A";  /* Display text for modem auto answer alt */
char TermTxtSerialInterruptsAl[26] = "Serial Interrupts  ~alt-Q";  /* Display text for serial interrupts al */
char TermTxtSerialAddressesAlt[26] = "Serial Addresses  ~alt-F8";  /* Display text for serial addresses alt */
char TermTxtDownloadFilePgdn[26] = "Download a File     ~PgDn";  /* Display text for download file pgdn */
char TermTxtUploadFilePgup[26] = "Upload a File       ~PgUp";  /* Display text for upload file pgup */
char TermTxtAsciiSettingsAltF7[26] = "ASCII Settings    ~alt-F7";  /* Display text for ASCII settings alt f7 */
char TermTxtCreateVariableAltF[29] = "Create Variable      ~alt-F4";  /* Display text for create variable alt f */
char TermTxtShowVariablesCtrlF[29] = "Show Variables      ~ctrl-F4";  /* Display text for show variables ctrl f */
char TermTxtBuiltVariablesCtrl[29] = "Built-in variables  ~ctrl-F5";  /* Display text for built variables ctrl */
char TermTxtModemSettingsAltO[27] = "Modem Settings      ~alt-O";  /* Display text for modem settings alt o */
char TermTxtGeneralSettingsAlt[27] = "General Settings    ~alt-E";  /* Display text for general settings alt */
char TermTxtModemPrefixesAltU[27] = "Modem Prefixes      ~alt-U";  /* Display text for modem prefixes alt u */
char TermTxtSaveSetupAltS[27] = "Save setup          ~alt-S";  /* Display text for save setup alt s */
char TermTxtEditApplicationsCt[28] = "Edit Applications  ~ctrl-F9";  /* Display text for edit applications ct */
char TermTxtRunApplicationAltC[28] = "Run Application      ~alt-C";  /* Display text for run application alt c */
char TermTxtProject[10] = " Project ";  /* Display text for project */
char TermTxtOptions[10] = " Options ";  /* Display text for options */
char TermTxtModem[8] = " Modem ";  /* Display text for modem */
char TermTxtTransfer[11] = " Transfer ";  /* Display text for transfer */
char TermTxtData[7] = " Data ";  /* Display text for data */
char TermTxtSetup[8] = " Setup ";  /* Display text for setup */
char TermTxtExternal[11] = " External ";  /* Display text for external */
char TermTxtEdit[9] = " ~E~dit ";  /* Display text for edit */
char TermTxtKill[9] = " ~K~ill ";  /* Display text for kill */
char TermTxtSaveas[9] = "~S~aveAs";  /* Display text for saveas */
char TermTxtLoad[9] = " ~L~oad ";  /* Display text for load */
char TermTxtFind[9] = " ~F~ind ";  /* Display text for find */
char TermTxtPrint[9] = "~P~rint ";  /* Display text for print */
char TermTxtDial[9] = " ~D~ial ";  /* Display text for dial */
char TermTxtCancel[9] = "~C~ancel";  /* Display text for cancel */
char TermTxtMark[9] = " ~M~ark ";  /* Display text for mark */
char TermTxtUnmark[9] = "~U~nmark";  /* Display text for unmark */
char TermTxtToggle[9] = "~T~oggle";  /* Display text for toggle */
char TermTxtHelp[9] = " ~H~ELP ";  /* Display text for help */
char TermTxtDialingDirectoryXx[35] = "Dialing Directory [~XXXXXXXX.XXX~]";  /* Display text for dialing directory xx */
char TermTxtAsciiText[15] = "  ~A~SCII Text";  /* Display text for ASCII text */
char TermTxtXmodem[11] = "  ~X~modem";  /* Display text for xmodem */
char TermTxtXmodemCrc[15] = "  Xmodem ~C~RC";  /* Display text for xmodem CRC */
char TermTxtXmodem1K[14] = "  Xmodem-~1~K";  /* Display text for xmodem1 k */
char TermTxtXmodem1KG[18] = "  Xmod~e~m-1K (G)";  /* Display text for xmodem1 kg */
char TermTxtYmodemBatch[21] = "  ~Y~modem (batch)  ";  /* Display text for ymodem batch */
char TermTxtYmodemG[15] = "  Ymodem (~G~)";  /* Display text for ymodem g */
char TermTxtZmodem[11] = "  ~Z~modem";  /* Display text for ZMODEM */
char TermTxtKermit[11] = "  ~K~ermit";  /* Display text for kermit */
char TermTxtExit[12] = "  ~E~xit...";  /* Display text for exit */
char TermTxtAsciiText2[11] = "ASCII Text";  /* Display text for ASCII text 2 */
char TermTxtXModemChecksum[19] = "X-Modem (Checksum)";  /* Display text for x modem checksum */
char TermTxtXmodemCrc2[11] = "Xmodem CRC";  /* Display text for xmodem CRC 2 */
char TermTxtXModem1K2[11] = "X-Modem-1K";  /* Display text for x modem1 k2 */
char TermTxtXModem1KG2[15] = "X-Modem-1K (G)";  /* Display text for x modem1 kg2 */
char TermTxtYModem[8] = "Y-Modem";  /* Display text for y modem */
char TermTxtYModemG2[12] = "Y-Modem (G)";  /* Display text for y modem g2 */
char TermTxtZModem2[8] = "Z-Modem";  /* Display text for z modem 2 */
char TermTxtKermit2[7] = "Kermit";  /* Display text for kermit 2 */
unsigned char MenuLabel157 = 65;  /* Menu label 157 */
char TermTxtDow[4] = "DOW";  /* Display text for dow */
char TermTxtAlarm[6] = "ALARM";  /* Display text for alarm */
char TermTxtAmpm[5] = "AMPM";  /* Display text for ampm */
char TermTxtApp0[5] = "APP0";  /* Display text for app 0 */
char TermTxtApp1[5] = "APP1";  /* Display text for app 1 */
char TermTxtApp2[5] = "APP2";  /* Display text for app 2 */
char TermTxtApp3[5] = "APP3";  /* Display text for app 3 */
char TermTxtApp4[5] = "APP4";  /* Display text for app 4 */
char TermTxtApp5[5] = "APP5";  /* Display text for app 5 */
char TermTxtApp6[5] = "APP6";  /* Display text for app 6 */
char TermTxtApp7[5] = "APP7";  /* Display text for app 7 */
char TermTxtApp8[5] = "APP8";  /* Display text for app 8 */
char TermTxtApp9[5] = "APP9";  /* Display text for app 9 */
char TermTxtBeep[5] = "BEEP";  /* Display text for beep */
char TermTxtBlip[5] = "BLIP";  /* Display text for blip */
char TermTxtCoff[5] = "COFF";  /* Display text for coff */
char TermTxtCon[4] = "CON";  /* Display text for con */
char TermTxtCursor[7] = "CURSOR";  /* Display text for cursor */
char TermTxtCurx[5] = "CURX";  /* Display text for curx */
char MenuLabel177[3] = "CUR";  /* Menu label 177 */
char TermTxtY[2] = "Y";  /* Display text for y */
char TermTxtDate[5] = "DATE";  /* Display text for date */
char MenuLabel180[4] = "DATE";  /* Menu label 180 */
char TermTxtTime[5] = "TIME";  /* Display text for time */
char TermTxtDay[4] = "DAY";  /* Display text for day */
char TermTxtDoy[4] = "DOY";  /* Display text for doy */
char TermTxtDtw[4] = "DTW";  /* Display text for dtw */
char TermTxtDwayoff[8] = "DWAYOFF";  /* Display text for dwayoff */
char TermTxtDwayon[7] = "DWAYON";  /* Display text for dwayon */
char TermTxtEgw[4] = "EGW";  /* Display text for egw */
char TermTxtEtw[4] = "ETW";  /* Display text for etw */
unsigned char MenuLabel189 = 70;  /* Menu label 189 */
char TermTxtYear[5] = "YEAR";  /* Display text for year */
char TermTxtHkeyoff[8] = "HKEYOFF";  /* Display text for hkeyoff */
char TermTxtHkeyon[7] = "HKEYON";  /* Display text for hkeyon */
char TermTxtHour[5] = "HOUR";  /* Display text for hour */
char TermTxtMhour[6] = "MHOUR";  /* Display text for mhour */
char TermTxtMin[4] = "MIN";  /* Display text for minimum */
char TermTxtMkill[6] = "MKILL";  /* Display text for mkill */
char TermTxtMonth[6] = "MONTH";  /* Display text for month */
char TermTxtMonthnum[9] = "MONTHNUM";  /* Display text for monthnum */
char TermTxtMstat[6] = "MSTAT";  /* Display text for mstat */
char TermTxtMusic[6] = "MUSIC";  /* Display text for music */
char TermTxtPcb[4] = "PCB";  /* Display text for pcb */
char TermTxtRcb[4] = "RCB";  /* Display text for rcb */
char TermTxtPhaser[7] = "PHASER";  /* Display text for phaser */
char TermTxtReset[6] = "RESET";  /* Display text for reset */
char TermTxtRestore[8] = "RESTORE";  /* Display text for restore */
char TermTxtRestore0[9] = "RESTORE0";  /* Display text for restore 0 */
char TermTxtRestore1[9] = "RESTORE1";  /* Display text for restore 1 */
char TermTxtRestore2[9] = "RESTORE2";  /* Display text for restore 2 */
char TermTxtRestore3[9] = "RESTORE3";  /* Display text for restore 3 */
char TermTxtRestore4[9] = "RESTORE4";  /* Display text for restore 4 */
char TermTxtRestore5[9] = "RESTORE5";  /* Display text for restore 5 */
char TermTxtRestore6[9] = "RESTORE6";  /* Display text for restore 6 */
char TermTxtRestore7[9] = "RESTORE7";  /* Display text for restore 7 */
char TermTxtRestore8[9] = "RESTORE8";  /* Display text for restore 8 */
char TermTxtRestore9[9] = "RESTORE9";  /* Display text for restore 9 */
char TermTxtRestoreall[11] = "RESTOREALL";  /* Display text for restoreall */
char TermTxtRevphaser[10] = "REVPHASER";  /* Display text for revphaser */
char TermTxtRipver[7] = "RIPVER";  /* Display text for ripver */
char TermTxtRmf[4] = "RMF";  /* Display text for rmf */
char TermTxtRtw[4] = "RTW";  /* Display text for rtw */
char TermTxtSave[5] = "SAVE";  /* Display text for save */
char TermTxtSave0[6] = "SAVE0";  /* Display text for save 0 */
char TermTxtSave1[6] = "SAVE1";  /* Display text for save 1 */
char TermTxtSave2[6] = "SAVE2";  /* Display text for save 2 */
char TermTxtSave3[6] = "SAVE3";  /* Display text for save 3 */
char TermTxtSave4[6] = "SAVE4";  /* Display text for save 4 */
char TermTxtSave5[6] = "SAVE5";  /* Display text for save 5 */
char TermTxtSave6[6] = "SAVE6";  /* Display text for save 6 */
char TermTxtSave7[6] = "SAVE7";  /* Display text for save 7 */
char TermTxtSave8[6] = "SAVE8";  /* Display text for save 8 */
char TermTxtSave9[6] = "SAVE9";  /* Display text for save 9 */
char TermTxtSaveall[8] = "SAVEALL";  /* Display text for saveall */
char TermTxtSbaroff[8] = "SBAROFF";  /* Display text for sbaroff */
char TermTxtSbaron[7] = "SBARON";  /* Display text for sbaron */
char TermTxtScb[4] = "SCB";  /* Display text for scb */
char TermTxtSec[4] = "SEC";  /* Display text for seconds */
char TermTxtSmf[4] = "SMF";  /* Display text for smf */
char TermTxtStatbar[8] = "STATBAR";  /* Display text for statbar */
char TermTxtStw[4] = "STW";  /* Display text for stw */
char TermTxtTaboff[7] = "TABOFF";  /* Display text for taboff */
char TermTxtTabon[6] = "TABON";  /* Display text for tabon */
char TermTxtTimezone[9] = "TIMEZONE";  /* Display text for timezone */
char TermTxtTwfont[7] = "TWFONT";  /* Display text for twfont */
char TermTxtTwh[4] = "TWH";  /* Display text for twh */
char TermTxtTwin[5] = "TWIN";  /* Display text for twin */
char TermTxtTww[4] = "TWW";  /* Display text for tww */
char TermTxtTwx0[5] = "TWX0";  /* Display text for twx 0 */
char TermTxtTwx1[5] = "TWX1";  /* Display text for twx 1 */
char TermTxtTwy0[5] = "TWY0";  /* Display text for twy 0 */
char TermTxtTwy1[5] = "TWY1";  /* Display text for twy 1 */
char TermTxtVt102Off[9] = "VT102OFF";  /* Display text for vt102 off */
char TermTxtVt102On[8] = "VT102ON";  /* Display text for vt102 on */
char TermTxtWday[5] = "WDAY";  /* Display text for wday */
char TermTxtWoy[4] = "WOY";  /* Display text for woy */
char TermTxtWoym[5] = "WOYM";  /* Display text for woym */
char TermTxtXy[3] = "XY";  /* Display text for xy */
char TermTxtXym[4] = "XYM";  /* Display text for xym */
char TermTxt1NormalFont80X43[31] = "  ~1~. Normal Font     80x43  ";  /* Display text for 1 normal font80 x43 */
char TermTxt2MicroansiFont91X4[31] = "  ~2~. MicroANSI Font  91x43  ";  /* Display text for 2 microansi font91 x4 */
char TermTxt3NormalFont80X25[31] = "  ~3~. Normal Font     80x25  ";  /* Display text for 3 normal font80 x25 */
char TermTxt4MicroansiFont91X2[31] = "  ~4~. MicroANSI Font  91x25  ";  /* Display text for 4 microansi font91 x2 */
char TermTxt5NormalFont40X25[31] = "  ~5~. Normal Font     40x25  ";  /* Display text for 5 normal font40 x25 */
char TermTxt6Exit[31] = "  ~6~. Exit                   ";  /* Display text for 6 exit */
char MenuLabel264[10] = "1       \037";  /* Menu label 264 */
char MenuLabel265[10] = "2       \037";  /* Menu label 265 */
char MenuLabel266[10] = "3       \037";  /* Menu label 266 */
char MenuLabel267[10] = "4       \037";  /* Menu label 267 */
char TermTxtCom1[14] = "   COM ~1~   ";  /* Display text for com 1 */
char TermTxtCom2[11] = "   COM ~2~";  /* Display text for com 2 */
char TermTxtCom3[11] = "   COM ~3~";  /* Display text for com 3 */
char TermTxtCom4[11] = "   COM ~4~";  /* Display text for com 4 */
char TermTxtExit2[10] = "   ~E~xit";  /* Display text for exit 2 */
char TermTxtHelp2[10] = "   ~H~elp";  /* Display text for help 2 */
char MenuLabel274[10] = "300     \037";  /* Menu label 274 */
char MenuLabel275[10] = "1200    \037";  /* Menu label 275 */
char MenuLabel276[10] = "2400    \037";  /* Menu label 276 */
char MenuLabel277[10] = "4800    \037";  /* Menu label 277 */
char MenuLabel278[10] = "9600    \037";  /* Menu label 278 */
char MenuLabel279[10] = "19200   \037";  /* Menu label 279 */
char MenuLabel280[10] = "38400   \037";  /* Menu label 280 */
char MenuLabel281[10] = "57600   \037";  /* Menu label 281 */
char MenuLabel282[10] = "115200  \037";  /* Menu label 282 */
char TermTxt300Baud[17] = "     ~3~00 baud ";  /* Display text for 300 baud */
char TermTxt1200Baud[16] = "    ~1~200 baud";  /* Display text for 1200 baud */
char TermTxt2400Baud[16] = "    ~2~400 baud";  /* Display text for 2400 baud */
char TermTxt4800Baud[16] = "    ~4~800 baud";  /* Display text for 4800 baud */
char TermTxt9600Baud[16] = "    9~6~00 baud";  /* Display text for 9600 baud */
char TermTxt19200Baud[16] = "  1~9~,200 baud";  /* Display text for 19200 baud */
char TermTxt38400Baud[16] = "  3~8~,400 baud";  /* Display text for 38400 baud */
char TermTxt57600Baud[16] = "  5~7~,600 baud";  /* Display text for 57600 baud */
char TermTxt115200Baud[16] = " 11~5~,200 baud";  /* Display text for 115200 baud */
char MenuLabel292[10] = "8       \037";  /* Menu label 292 */
char MenuLabel293[10] = "7       \037";  /* Menu label 293 */
char TermTxt8Bits[14] = "  ~8~ bits   ";  /* Display text for 8 bits */
char TermTxt7Bits[11] = "  ~7~ bits";  /* Display text for 7 bits */
char MenuLabel296[10] = "None    \037";  /* Menu label 296 */
char MenuLabel297[10] = "Odd     \037";  /* Menu label 297 */
char MenuLabel298[10] = "Even    \037";  /* Menu label 298 */
char TermTxtNoParity[20] = "   ~N~o Parity     ";  /* Display text for no parity */
char TermTxtOddParity[16] = "   ~O~dd Parity";  /* Display text for odd parity */
char TermTxtEvenParity[17] = "   ~E~ven Parity";  /* Display text for even parity */
char TermTxtExit3[10] = "   E~x~it";  /* Display text for exit 3 */
char TermTxt1Bit[15] = "   ~1~ bit    ";  /* Display text for 1 bit */
char TermTxt2Bits[12] = "   ~2~ bits";  /* Display text for 2 bits */
char MenuLabel305[10] = "Default \037";  /* Menu label 305 */
char TermTxtDefault[13] = "   ~D~efault";  /* Display text for default */
char TermTxtPrefix1[17] = "   Prefix ~1~   ";  /* Display text for prefix 1 */
char TermTxtPrefix2[14] = "   Prefix ~2~";  /* Display text for prefix 2 */
char TermTxtPrefix3[14] = "   Prefix ~3~";  /* Display text for prefix 3 */
char TermTxtSuffix[17] = "   Suffix ~A~   ";  /* Display text for suffix */
char TermTxtSuffixB[14] = "   Suffix ~B~";  /* Display text for suffix b */
char TermTxtSuffixC[15] = "   Suffix ~C~";  /* Display text for suffix c */
