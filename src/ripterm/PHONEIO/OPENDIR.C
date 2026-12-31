/* Open the dialing directory and center the file name. */

#include <dos.h>

extern char DefaultPort;
extern unsigned DefaultBaud, DefaultBaudHi;
extern unsigned HostBuffer, HostBufSeg;
extern int PhoneHandle;
extern int TermTxt250;
extern unsigned PhoneRow, PhoneBuf12;
extern char far *TermDialingDirectoryXxPtr;
extern char FirstuseFlag;
extern char PhoneioFmtCantOpenFileS[];
extern char PhoneioFmtDialingDirectoryS[];
extern char PhoneEntry[];
extern int DialValue4;
extern unsigned DialValue3, OpenDirectoryValue;
extern int far close();
extern long far filelength();
extern int far open();
extern int far sprintf();
extern int far strcpy();
extern int far strlen();
extern long far StripDir();
extern int far CountChar(char far *, char);
extern int far Message();

int far ReadEntry() {}
int far WriteEntry() {}
int far InitDirectory() {}

int far OpenDirectory(char far *path)
{
    int i;

    if (PhoneHandle != -1) {
        close(PhoneHandle);
        PhoneHandle = -1;
    }
    if ((PhoneHandle = open(path, 0x8104, 0600)) == -1) {
        Message(-1, PhoneioFmtCantOpenFileS, path);

        PhoneHandle = -1;
        return -1;
    }
    if (!filelength(PhoneHandle)) {
        if (InitDirectory(PhoneHandle) == -1) {
            PhoneHandle = -1;
            return -1;
        }
    } else if (FirstuseFlag != 0) {
        i = 0;
        do {
            if (!(ReadEntry(i, PhoneEntry))) {
                break;
            }
            DialValue4 = DefaultPort;
            _AX = DefaultBaudHi;
            _DX = DefaultBaud;
            OpenDirectoryValue = _AX;
            DialValue3 = _DX;
            WriteEntry(i, PhoneEntry);
            i++;
        } while (i < 100);
    }

    FirstuseFlag = 0;
    strcpy(HostBuffer, HostBufSeg, path);
    sprintf(TermDialingDirectoryXxPtr, PhoneioFmtDialingDirectoryS,
            StripDir(HostBuffer, HostBufSeg));
    i = (strlen(TermDialingDirectoryXxPtr)) -
        (CountChar(TermDialingDirectoryXxPtr, '~'));
    _AX = FP_SEG(TermDialingDirectoryXxPtr);
    _DX = FP_OFF(TermDialingDirectoryXxPtr);
    PhoneBuf12 = _AX;
    PhoneRow = _DX;
    TermTxt250 = (293 - ((i / 2) << 3)) - ((i % 2) << 2);
    return PhoneHandle;
}
