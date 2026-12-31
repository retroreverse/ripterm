/* Dial. */

#include <ctype.h>

#pragma option -a-

typedef struct {
    int left;  /* Left */
    int top;  /* Top */
    int width;  /* Horizontal extent */
    int height;  /* Vertical extent */
} WinRect;

typedef struct {
    char pad1[18];  /* Layout padding */
    int (far *readChar)(void far *port);  /* Read character callback */
    int (far *rxCount)(void far *port);  /* Receive count callback */
    char pad2[4];  /* Layout padding */
    void (far *closePort)(void far *port);  /* Close port callback */
    void (far *setParams)(void far *port, long baud, char parity,  /* Set parameters callback */
                          int dataBits, int stopBits);
    char pad3[12];  /* Layout padding */
    void (far *setDtr)(void far *port, int state);  /* Set DTR callback */
} PortRec;

typedef struct {
    char name[25];  /* Name string */
    char number[25];  /* Entry number */
    int port;  /* Port reference */
    long baud;  /* Baud */
    char dataBits;  /* Data bits */
    char stopBits;  /* Stop bits */
    char parity;  /* Parity */
    char pad[21];  /* Layout padding */
    char hasNumber;  /* Has number */
} PhoneRec;

#pragma option -a.

extern char LastCarrier;  /* Last carrier shared across routines */
extern PortRec far *ComPort;  /* Com port shared across routines */
extern int PortNumber;  /* Port number shared across routines */
extern int Parity;  /* Parity shared across routines */
extern int StopBits;  /* Stop bits shared across routines */
extern int DataBits;  /* Data bits shared across routines */
extern long BaudRate;  /* Baud rate shared across routines */
extern char PortLocked;  /* Port locked shared across routines */
extern char LeaveDtr;  /* Leave DTR shared across routines */
extern char ReplyState;  /* Reply state shared across routines */
extern long DialValue5;  /* Referenced by Dial */
extern char Marked[];  /* Marked shared across routines */
extern int DialValue24;  /* Referenced by Dial */
extern int DialCtrl;  /* Referenced by Dial */
extern int DialCancelRect;  /* Referenced by Dial */
extern int DialDeleteRect;  /* Referenced by Dial */
extern char DialFmtX[];  /* Format template for Dial */
extern char DialFmtD[];  /* Format template for Dial */
extern char DialTxtSettingsDialog[];  /* Display text for Dial */
extern char DialTxtM[];  /* Display text for Dial */
extern char DialTxtMaximumAttemptsRea[];  /* Display text for Dial */
extern char DialData4[];  /* Referenced by Dial */
extern char DialTxtReDialing[];  /* Display text for Dial */
extern char DialTxtConnected[];  /* Display text for Dial */
extern char DialTxtConnect[];  /* Display text for Dial */
extern char DialTxtNoCarrier[];  /* Display text for Dial */
extern char DialTxtNoConnectionReDial[];  /* Display text for Dial */
extern char DialTxtBusy[];  /* Display text for Dial */
extern char DialTxtSystemBusyReDialin[];  /* Display text for Dial */
extern char DialTxtVoice[];  /* Display text for Dial */
extern char DialTxtHumanVoiceDetected[];  /* Display text for Dial */
extern char DialTxtNoDialtone[];  /* Display text for Dial */
extern char DialTxtNoDialToneAborting[];  /* Display text for Dial */
extern char DialTxtDialAborted[];  /* Display text for Dial */
extern char DialTxtDeletedFromList[];  /* Display text for Dial */
extern long PaneSize;  /* Pane size shared across routines */
extern PhoneRec PhoneEntry;  /* Phone entry shared across routines */
extern char SystemPath[];  /* System path shared across routines */
extern long DialValue2;  /* Referenced by Dial */
extern int DialPtr;  /* Referenced by Dial */
extern int DialSeconds;  /* Shared by Dial and DialDefaults */
extern int KeyCode;  /* Key code shared across routines */
extern long DialPtr2;  /* Shared by Dial and DialStatus */
extern long DialValue23;  /* Referenced by Dial */
extern long DialValue21;  /* Referenced by Dial */
extern long DialValue19;  /* Referenced by Dial */
extern void far *DialValue17;  /* Shared by Dial and DialStatus */
extern int DialValue15;  /* Referenced by Dial */
extern int DialValue14;  /* Shared by Dial and DialStatus */
extern int DialValue13;  /* Shared by Dial and DialStatus */
extern char DialBuf[];  /* Working buffer used by Dial */
extern int DialValue12;  /* Referenced by Dial */
extern int DialValue11;  /* Referenced by Dial */
extern int DialY;  /* Dial y shared across routines */
extern int DialX;  /* Dial x shared across routines */
extern PhoneRec far *DialValue10;  /* Shared by Dial and DialStatus */
extern char far *DialValue8;  /* Shared by Dial and DialStatus */

long far atol(const char far *s);
int far bioskey(int cmd);
void far delay(unsigned ms);
void far SendControl(char far *s);
int far Carrier(void);
void far DrawStatus(void);
void far SendString(char far *s);
void far RaisedBox(int l, int t, int r, int b);
void far Trill(void);
char far * far FoldReply(char far *s);
int far GetMouse(int far *x, int far *y);
void far ShowMouse(void);
void far HideMouse(void);
int far Today(void);
char far * far Format(char far *fmt, ...);
void far * far localtime(long far *t);
int far mkdir(const char far *path);
void far CloseWindow(WinRect far *win);
WinRect far * far OpenWindow(int l, int t, int w, int h,
                             int c1, int c2, int c3);
int far DialogKey(int count, void far *btns);
int far DoDialog(WinRect far *win, int x, int y, int count, void far *btns);
void far ShowButtons(WinRect far *win, int count, void far *btns);
void far LowMemory(long size, char far *label);
void far WriteEntry(int idx, PhoneRec far *entry);
void far ShowHelp(int topic);
void far SetPortMode(void);
void far ResetPortMode(void);
void far StartPort(void);
void far setmem(void far *dst, unsigned len, char val);
void far sleep(unsigned secs);
unsigned far strftime(char far *dst, unsigned max, char far *fmt,
                      void far *tm);
char far * far strstr(const char far *s1, const char far *s2);
long far time(long far *t);

/* Local call target for BCC. The object joiner resolves DialLabels in its own module. */
void far DialLabels(int x1, int y1, int x2, int y2) {}
/* Local call target for BCC. The object joiner resolves DialText in its own module. */
void far DialText(int x1, int y1, int x2, int y2, char far *s) {}
/* Local call target for BCC. The object joiner resolves DialMessage in its own module. */
void far DialMessage(char far *s) {}
/* Local call target for BCC. The object joiner resolves DialStatus in its own module. */
void far DialStatus(void) {}
/* Local call target for BCC. The object joiner resolves NextNumber in its own module. */
int far NextNumber(int idx) {}
/* Local call target for BCC. The object joiner resolves DialString in its own module. */
char far * far DialString(PhoneRec far *entry, char far *num) {}
/* Local call target for BCC. The object joiner resolves SendDial in its own module. */
void far SendDial(char far *s) {}

/* Handle dial. Uses OpenWindow and SendString. */
void far Dial(PhoneRec far *entry, int index)
{
    int winX, winY, winRight, winBottom;  /* Passed to DialLabels, Window y, Window right, Window bottom */
    int mouseX, mouseY;  /* Passed to GetMouse, Mouse y */
    int gotEol;  /* Got end of line */
    int btnCount;  /* Passed to DialogKey */
    char far *connPtr;  /* Result from strstr */
    char far *numPtr;  /* Number pointer */
    char far *dialStr;  /* Result from DialString */
    WinRect far *win;  /* Result from OpenWindow */
    int sendConn;  /* Send conn */
    int hadCarrier;  /* Result from Carrier */
    char reply[256];  /* Passed to strstr */
    int attempts[100];  /* Passed to setmem */
    int idx;

    sendConn = 0;
    DialValue15 = DialSeconds;
    setmem(attempts, 200, 0);
    DialValue13 = 0;
    if ((win = OpenWindow(60, 100, 496, 150, 7, 7, 13)) == 0) {
        LowMemory(PaneSize, DialTxtSettingsDialog);
        return;
    }
    HideMouse();
    DialX = winX = win->left;
    DialY = winY = win->top;
    DialValue11 = winRight = winX + win->width - 1;
    DialValue12 = winBottom = winY + win->height - 1;
    if (index >= 0) {
        DialCtrl = 66;
        DialCancelRect = 217;
        DialDeleteRect = 364;
        btnCount = 5;
    } else {
        DialCtrl = 103;
        DialCancelRect = 294;
        btnCount = 4;
    }
    RaisedBox(win->left + 12, win->top + 9,
              win->left + win->width - 13, win->top + win->height - 10);
    ShowButtons(win, btnCount, &DialCtrl);
    DialLabels(winX, winY, winRight, winBottom);
    time(&DialPtr2);
    if (index >= 0) {
        attempts[index]++;
        goto load_attempts;
    }
    DialValue13++;
redial:
    if (index >= 0 && DialValue13 == 0)
        DialValue13++;
    if (index >= 0 &&
        (entry->baud != BaudRate || entry->stopBits != StopBits ||
         entry->dataBits != DataBits || entry->parity != Parity ||
         entry->port != PortNumber)) {
        BaudRate = entry->baud;
        StopBits = entry->stopBits;
        DataBits = entry->dataBits;
        Parity = entry->parity;
        if (entry->port != PortNumber) {
            PortNumber = entry->port;
            if (Carrier()) {
                if (LeaveDtr != 0) {
                    ResetPortMode();
                    ComPort->setDtr(ComPort, 0);
                } else {
                    SetPortMode();
                }
            } else if (LeaveDtr != 0) {
                ResetPortMode();
                ComPort->setDtr(ComPort, 0);
            }
            ComPort->closePort(ComPort);
            ComPort = 0;
            StartPort();
        } else {
            ComPort->setParams(ComPort, BaudRate, (char)Parity,
                               DataBits, StopBits);
        }
    }
    hadCarrier = Carrier();
    DrawStatus();
    ShowMouse();
    DialValue10 = entry;
    numPtr = DialValue8 = entry->number;
    time(&DialValue19);
    DialValue23 = DialValue19;
    DialValue17 = localtime(&DialValue19);
    DialValue14 = DialValue15;
    reply[0] = 0;
    DialValue24 = 0;
    DialStatus();
    if (index < 0 || entry->hasNumber)
        dialStr = DialString(entry, numPtr);
    else
        dialStr = DialTxtM;
    SendDial(FoldReply(dialStr));
    goto poll_mouse;
    for (;;) {
        time(&DialValue21);
        if (DialValue21 > DialValue23) {
            HideMouse();
            strftime(DialBuf, 80, DialFmtX, localtime(&DialValue21));
            DialValue23 = DialValue21;
            DialValue14 = DialValue15 - (int)(DialValue21 - DialValue19);
            DialText(DialX + 271, DialY + 52, DialX + 341,
                     DialY + 64, DialBuf);
            DialText(DialX + 419, DialY + 52, DialX + 462,
                     DialY + 64, Format(DialFmtD, DialValue14));
            ShowMouse();
            if (DialValue14 <= 0) {
                SendControl(FoldReply(DialTxtM));
                DialValue13++;
                if (index >= 0)
                    attempts[index] = DialValue13;
                if (DialValue13 > 999) {
                    HideMouse();
                    DialMessage(DialTxtMaximumAttemptsRea);
                    ShowMouse();
                    while (ComPort->readChar(ComPort) > 0)
                        ;
                    sleep(2);
                    if (index < 0)
                        goto finish;
                    Marked[index] = 0;
                    if ((index = NextNumber(index)) != -1)
                        goto next_entry;
                    goto finish;
                }
                HideMouse();
                DialMessage(DialData4);
                ShowMouse();
                sleep(2);
                while (ComPort->readChar(ComPort) > 0)
                    ;
                if (index < 0)
                    goto redial;
                if ((index = NextNumber(index)) != -1)
                    goto next_entry;
                goto finish;
            }
        }
        if (!hadCarrier && (LastCarrier = (char)Carrier()) == 1) {
            Trill();
            HideMouse();
            ReplyState = 0;
            DialMessage(DialTxtConnected);
            ShowMouse();
            if (index >= 0) {
                Marked[index] = 0;
                DialValue2++;
                DialPtr = Today();
                WriteEntry(index, &PhoneEntry);
                if (SystemPath[0])
                    mkdir(SystemPath);
            }
            goto finish;
        }
        if ((KeyCode = ComPort->readChar(ComPort)) > 0) {
            if (KeyCode == 12) {
                reply[0] = 0;
                DialValue24 = 0;
            } else if (KeyCode == 0x0a || KeyCode == 0x0d) {
                reply[0] = 0;
                DialValue24 = 0;
            } else if (KeyCode == 8) {
                if (DialValue24 != 0) {
                    DialValue24--;
                    reply[DialValue24] = 0;
                }
            } else {
                if (DialValue24 == 255) {
                    for (idx = 1; idx < 256; idx++)
                        reply[idx - 1] = reply[idx];
                    reply[DialValue24 - 1] = (char)KeyCode;
                } else {
                    reply[DialValue24] = (char)KeyCode;
                    DialValue24++;
                }
                reply[DialValue24] = 0;
            }
        }
        if (strstr(reply, DialTxtConnect)) {
            HideMouse();
            DialMessage(DialTxtConnected);
            ShowMouse();
            Trill();
            gotEol = 0;
            if (index >= 0) {
                Marked[index] = 0;
                DialValue2++;
                DialPtr = Today();
                WriteEntry(index, &PhoneEntry);
                if (SystemPath[0])
                    mkdir(SystemPath);
            }
            for (index = 0; index < 10; index++) {
                delay(25);
                while (!gotEol && ComPort->rxCount(ComPort) > 0) {
                    if ((KeyCode = ComPort->readChar(ComPort)) > 0) {
                        if (KeyCode == 12) {
                            gotEol = 1;
                        } else if (KeyCode == 0x0a || KeyCode == 0x0d) {
                            gotEol = 1;
                        } else {
                            if (DialValue24 == 255) {
                                for (idx = 1; idx < 256; idx++)
                                    reply[idx - 1] = reply[idx];
                                reply[DialValue24 - 1] = (char)KeyCode;
                            } else {
                                reply[DialValue24] = (char)KeyCode;
                                DialValue24++;
                            }
                            reply[DialValue24] = 0;
                        }
                    }
                }
            }
            if ((connPtr = strstr(reply, DialTxtConnect)) != 0) {
                connPtr += 7;
                while (*connPtr != 0 && !isdigit(*connPtr))
                    connPtr++;
                if (*connPtr != 0 && isdigit(*connPtr)) {
                    DialValue5 = atol(connPtr);
                    if (DialValue5 != BaudRate && PortLocked == 0) {
                        BaudRate = DialValue5;
                        ComPort->setParams(ComPort, BaudRate, (char)Parity,
                                           DataBits, StopBits);
                    }
                } else {
                    DialValue5 = 0;
                }
            }
            if (reply[0] != 0)
                sendConn = 1;
            goto finish;
        }
        if (strstr(reply, DialTxtNoCarrier)) {
            HideMouse();
            DialMessage(DialTxtNoConnectionReDial);
            ShowMouse();
            SendControl(FoldReply(DialTxtM));
            sleep(2);
            while (ComPort->readChar(ComPort) > 0)
                ;
            DialValue13++;
            if (index >= 0)
                attempts[index] = DialValue13;
            if (DialValue13 > 999) {
                HideMouse();
                DialMessage(DialTxtMaximumAttemptsRea);
                ShowMouse();
                while (ComPort->readChar(ComPort) > 0)
                    ;
                sleep(2);
                if (index < 0)
                    goto finish;
                Marked[index] = 0;
                if ((index = NextNumber(index)) != -1)
                    goto next_entry;
                goto finish;
            }
            if (index < 0)
                goto redial;
            if ((index = NextNumber(index)) != -1)
                goto next_entry;
            goto finish;
        }
        if (strstr(reply, DialTxtBusy)) {
            HideMouse();
            DialMessage(DialTxtSystemBusyReDialin);
            ShowMouse();
            SendControl(FoldReply(DialTxtM));
            sleep(2);
            DialValue13++;
            if (index >= 0)
                attempts[index] = DialValue13;
            if (DialValue13 > 999) {
                HideMouse();
                DialMessage(DialTxtMaximumAttemptsRea);
                ShowMouse();
                while (ComPort->readChar(ComPort) > 0)
                    ;
                sleep(2);
                if (index < 0)
                    goto finish;
                Marked[index] = 0;
                if ((index = NextNumber(index)) != -1)
                    goto next_entry;
                goto finish;
            }
            if (index < 0)
                goto redial;
            if ((index = NextNumber(index)) != -1)
                goto next_entry;
            goto finish;
        }
        if (strstr(reply, DialTxtVoice)) {
            HideMouse();
            DialMessage(DialTxtHumanVoiceDetected);
            ShowMouse();
            SendControl(FoldReply(DialTxtM));
            sleep(2);
            while (ComPort->readChar(ComPort) > 0)
                ;
            if (index < 0)
                goto finish;
            Marked[index] = 0;
            if ((index = NextNumber(index)) == -1)
                goto finish;
            entry = &PhoneEntry;
            DialValue13 = attempts[index];
        } else if (strstr(reply, DialTxtNoDialtone)) {
            HideMouse();
            DialMessage(DialTxtNoDialToneAborting);
            ShowMouse();
            SendControl(FoldReply(DialTxtM));
            sleep(2);
            while (ComPort->readChar(ComPort) > 0)
                ;
            goto finish;
        }
        if (bioskey(1)) {
            KeyCode = bioskey(1);
            if ((KeyCode & 0xff) == 27) {
                bioskey(0);
                HideMouse();
                DialMessage(DialTxtDialAborted);
                ShowMouse();
                SendControl(FoldReply(DialTxtM));
                sleep(2);
                while (ComPort->readChar(ComPort) > 0)
                    ;
                goto finish;
            }
            KeyCode = KeyCode >> 8;
            if (KeyCode == 72) {
                bioskey(0);
                if (++DialValue15 > 99)
                    DialValue15 = 99;
            } else if (KeyCode == 80) {
                bioskey(0);
                if (--DialValue15 <= 0)
                    DialValue15 = 0;
            }
            if (KeyCode == 59) {
                bioskey(0);
                ShowHelp(10);
                goto poll_mouse;
            }
            if (KeyCode == 57) {
                bioskey(0);
                HideMouse();
                DialMessage(DialTxtReDialing);
                ShowMouse();
                SendControl(FoldReply(DialTxtM));
                DialValue13++;
                if (index >= 0)
                    attempts[index] = DialValue13;
                if (DialValue13 > 999) {
                    HideMouse();
                    DialMessage(DialTxtMaximumAttemptsRea);
                    ShowMouse();
                    while (ComPort->readChar(ComPort) > 0)
                        ;
                    sleep(2);
                    if (index < 0)
                        goto finish;
                    Marked[index] = 0;
                    if ((index = NextNumber(index)) != -1)
                        goto next_entry;
                    goto finish;
                }
                sleep(2);
                if (index < 0)
                    goto redial;
                if ((index = NextNumber(index)) != -1)
                    goto next_entry;
                goto finish;
            }
            if (DialogKey(btnCount, &DialCtrl))
                goto handle_dialog;
            bioskey(0);
        }
poll_mouse:
        if (GetMouse(&mouseX, &mouseY) & 1) {
handle_dialog:
            idx = DoDialog(win, mouseX, mouseY, btnCount, &DialCtrl);
            if (bioskey(1))
                bioskey(0);
            if (idx < 0)
                goto poll_mouse;
            switch (idx) {
            case 0:
                HideMouse();
                DialMessage(DialTxtReDialing);
                ShowMouse();
                SendControl(FoldReply(DialTxtM));
                DialValue13++;
                if (index >= 0)
                    attempts[index] = DialValue13;
                if (DialValue13 > 999) {
                    HideMouse();
                    DialMessage(DialTxtMaximumAttemptsRea);
                    ShowMouse();
                    while (ComPort->readChar(ComPort) > 0)
                        ;
                    sleep(2);
                    if (index < 0)
                        goto finish;
                    Marked[index] = 0;
                    if ((index = NextNumber(index)) != -1)
                        goto next_entry;
                    goto finish;
                }
                sleep(2);
                while (ComPort->readChar(ComPort) > 0)
                    ;
                if (index < 0)
                    goto redial;
                if ((index = NextNumber(index)) != -1)
                    goto next_entry;
                goto finish;
            case 1:
                HideMouse();
                DialMessage(DialTxtDialAborted);
                ShowMouse();
                SendControl(FoldReply(DialTxtM));
                sleep(2);
                while (ComPort->readChar(ComPort) > 0)
                    ;
                goto finish;
            case 2:
                if (++DialValue15 > 99)
                    DialValue15 = 99;
                goto poll_mouse;
            case 3:
                if (--DialValue15 <= 0)
                    DialValue15 = 0;
                goto poll_mouse;
            case 4:
                HideMouse();
                DialMessage(DialTxtDeletedFromList);
                ShowMouse();
                SendControl(FoldReply(DialTxtM));
                sleep(2);
                while (ComPort->readChar(ComPort) > 0)
                    ;
                Marked[index] = 0;
                if ((index = NextNumber(index)) == -1)
                    goto finish;
next_entry:
                entry = &PhoneEntry;
load_attempts:
                DialValue13 = attempts[index];
                goto redial;
            }
            goto poll_mouse;
        }
    }
finish:
    LastCarrier = (char)Carrier();
    HideMouse();
    CloseWindow(win);
    if (sendConn)
        SendString(reply);
    DrawStatus();
    ShowMouse();
}
