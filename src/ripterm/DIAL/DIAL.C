/* Dial. */

#include <ctype.h>

#pragma option -a-

typedef struct {
    int left;
    int top;
    int width;
    int height;
} WinRect;

typedef struct {
    char pad1[0x12];
    int (far *readChar)(void far *port);
    int (far *rxCount)(void far *port);
    char pad2[4];
    void (far *closePort)(void far *port);
    void (far *setParams)(void far *port, long baud, char parity,
                          int dataBits, int stopBits);
    char pad3[0x0c];
    void (far *setDtr)(void far *port, int state);
} PortRec;

typedef struct {
    char name[0x19];
    char number[0x19];
    int port;
    long baud;
    char dataBits;
    char stopBits;
    char parity;
    char pad[0x15];
    char hasNumber;
} PhoneRec;

#pragma option -a.

extern char LastCarrier;
extern PortRec far *ComPort;
extern int PortNumber;
extern int Parity;
extern int StopBits;
extern int DataBits;
extern long BaudRate;
extern char PortLocked;
extern char LeaveDtr;
extern char ReplyState;
extern long DialValue5;
extern char Marked[];
extern int DialValue24;
extern int DialCtrl;
extern int DialCancelRect;
extern int DialDeleteRect;
extern char DialFmtX[];
extern char DialFmtD[];
extern char DialTxtSettingsDialog[];
extern char DialTxtM[];
extern char DialTxtMaximumAttemptsRea[];
extern char DialData4[];
extern char DialTxtReDialing[];
extern char DialTxtConnected[];
extern char DialTxtConnect[];
extern char DialTxtNoCarrier[];
extern char DialTxtNoConnectionReDial[];
extern char DialTxtBusy[];
extern char DialTxtSystemBusyReDialin[];
extern char DialTxtVoice[];
extern char DialTxtHumanVoiceDetected[];
extern char DialTxtNoDialtone[];
extern char DialTxtNoDialToneAborting[];
extern char DialTxtDialAborted[];
extern char DialTxtDeletedFromList[];
extern long PaneSize;
extern PhoneRec PhoneEntry;
extern char SystemPath[];
extern long DialValue2;
extern int DialPtr;
extern int DialSeconds;
extern int KeyCode;
extern long DialPtr2;
extern long DialValue23;
extern long DialValue21;
extern long DialValue19;
extern void far *DialValue17;
extern int DialValue15;
extern int DialValue14;
extern int DialValue13;
extern char DialBuf[];
extern int DialValue12;
extern int DialValue11;
extern int DialY;
extern int DialX;
extern PhoneRec far *DialValue10;
extern char far *DialValue8;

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

void far DialLabels(int x1, int y1, int x2, int y2) {}
void far DialText(int x1, int y1, int x2, int y2, char far *s) {}
void far DialMessage(char far *s) {}
void far DialStatus(void) {}
int far NextNumber(int idx) {}
char far * far DialString(PhoneRec far *entry, char far *num) {}
void far SendDial(char far *s) {}

void far Dial(PhoneRec far *entry, int index)
{
    int winX, winY, winRight, winBottom;
    int mouseX, mouseY;
    int gotEol;
    int btnCount;
    char far *connPtr;
    char far *numPtr;
    char far *dialStr;
    WinRect far *win;
    int sendConn;
    int hadCarrier;
    char reply[256];
    int attempts[100];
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
        DialCtrl = 0x42;
        DialCancelRect = 0xd9;
        DialDeleteRect = 0x16c;
        btnCount = 5;
    } else {
        DialCtrl = 0x67;
        DialCancelRect = 0x126;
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
            DialText(DialX + 0x10f, DialY + 0x34, DialX + 0x155,
                     DialY + 0x40, DialBuf);
            DialText(DialX + 0x1a3, DialY + 0x34, DialX + 0x1ce,
                     DialY + 0x40, Format(DialFmtD, DialValue14));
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
            if (KeyCode == 0x0c) {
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
                        if (KeyCode == 0x0c) {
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
            if (KeyCode == 0x48) {
                bioskey(0);
                if (++DialValue15 > 99)
                    DialValue15 = 99;
            } else if (KeyCode == 0x50) {
                bioskey(0);
                if (--DialValue15 <= 0)
                    DialValue15 = 0;
            }
            if (KeyCode == 0x3b) {
                bioskey(0);
                ShowHelp(10);
                goto poll_mouse;
            }
            if (KeyCode == 0x39) {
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
