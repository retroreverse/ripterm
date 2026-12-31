/* Open the dialing directory and center the file name. */

#include <dos.h>

extern char DefaultPort;  /* Default port shared across routines */
extern unsigned DefaultBaud, DefaultBaudHi;  /* Used together in GetModem */
extern unsigned HostBuffer, HostBufSeg;  /* Used together in CopyEntries */
extern int PhoneHandle;  /* Phone handle shared across routines */
extern int TermTxt250;  /* Display text for EditEntries */
extern unsigned PhoneRow, PhoneBuf12;  /* Used together in OpenDirectory */
extern char far *TermDialingDirectoryXxPtr;  /* Referenced by OpenDirectory */
extern char FirstuseFlag;  /* Shared by FirstSetup and OpenDirectory */
extern char PhoneioFmtCantOpenFileS[];  /* Format template for CopyEntries */
extern char PhoneioFmtDialingDirectoryS[];  /* Format template for OpenDirectory */
extern char PhoneEntry[];  /* Phone entry shared across routines */
extern int DialValue4;  /* Shared by ClearEntry and OpenDirectory */
extern unsigned DialValue3, OpenDirectoryValue;  /* Used together in OpenDirectory */
extern int far close();
extern long far filelength();
extern int far open();
extern int far sprintf();
extern int far strcpy();
extern int far strlen();
extern long far StripDir();
extern int far CountChar(char far *, char);
extern int far Message();

/* Local call target for BCC. The object joiner resolves ReadEntry in its own module. */
int far ReadEntry() {}
/* Local call target for BCC. The object joiner resolves WriteEntry in its own module. */
int far WriteEntry() {}
/* Local call target for BCC. The object joiner resolves InitDirectory in its own module. */
int far InitDirectory() {}

/* Open the dialing directory and center the file name. Return PhoneHandle. */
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
