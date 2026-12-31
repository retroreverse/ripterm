/* Load a phone directory record into the edit dialog fields. */

#include <mem.h>
#include <string.h>

extern int PortNumber;  /* Port number shared across routines */
extern char Parity, StopBits, DataBits;  /* Used together in ClearEntry */
extern long BaudRate;  /* Baud rate shared across routines */
extern char EntryPath[], EntryName[], EntryPhone[];  /* Used together in GetEntry */
extern char far *PhoneEdValue[];  /* Phone ed value shared across routines */
extern char far *MenuLabel274Ptr, *MenuLabel275Ptr, *MenuLabel276Ptr;  /* Used together in GetEntry */
extern char far *MenuLabel277Ptr, *MenuLabel278Ptr, *MenuLabel279Ptr;  /* Used together in GetEntry */
extern char far *MenuLabel280Ptr, *MenuLabel281Ptr, *MenuLabel282Ptr;  /* Used together in GetEntry */
extern char far *MenuLabel292Ptr, *MenuLabel293Ptr;  /* Used together in GetEntry */
extern char far *MenuLabel296Ptr[];  /* Menu label296 pointer shared across routines */
extern char far *MenuLabel264Ptr2, *MenuLabel265Ptr2;  /* Used together in GetEntry */
extern char far *MenuLabel305Ptr[];  /* Shared by EditEntry and GetEntry */
extern char far *MenuLabel305Ptr2[];  /* Shared by EditEntry and GetEntry */
extern char GetEntryCtrl[];  /* Referenced by GetEntry */
extern char far *PhoneEdLabel7Ptr, *PhoneEdLabel8Ptr, *PhoneEdLabel9Ptr;  /* Used together in GetEntry */
extern char far *PhoneEdLabel10Ptr, *PhoneEdLabel7Ptr2, *PhoneEdLabel7Ptr3;  /* Used together in GetEntry */
extern char far *PhoneEdLabel11Ptr;  /* Referenced by GetEntry */
extern char PhoneEdModemState, PhoneEdFlag2, PhoneEdFlag;  /* Used together in GetEntry */
extern char EditParity, EditStops, EditBits;  /* Used together in ApplyModem */
extern long EditBaud;  /* Edit baud shared across routines */
extern int EditPort;  /* Edit port shared across routines */
extern char PhoneEdBuf3[], PhoneEdBuf2[];  /* Used together in GetEntry */
extern int PhoneEdValue3;  /* Shared by GetEntry and PutEntry */
extern long PhoneEdValue2;  /* Shared by GetEntry and PutEntry */
extern char PhoneEdFlag7, PhoneEdFlag6, PhoneEdFlag5;  /* Used together in GetEntry */
extern char PhoneEdBuf[];  /* Working buffer used by GetEntry */
extern char PhoneEdFlag4, PhoneEdFlag3, PhoneEdCtrl;  /* Used together in GetEntry */
extern void far TrimRight();

/* Load a phone directory record into the edit dialog fields. Called by EditEntry. */
void far GetEntry(void far *entry)
{
    int i;

    for (i = 0; i < 24; i++)
        GetEntryCtrl[i * 56] = 0;
    if (!entry) {
        setmem(PhoneEdBuf3, 100, 0);
        PhoneEdValue3 = PortNumber;
        PhoneEdValue2 = BaudRate;
        PhoneEdFlag7 = DataBits;
        PhoneEdFlag6 = StopBits;
        PhoneEdFlag5 = Parity;
        PhoneEdFlag4 = 1;
    } else {
        movmem(entry, PhoneEdBuf3, 100);
    }
    strcpy(EntryName, PhoneEdBuf3);
    strcpy(EntryPhone, PhoneEdBuf2);
    strcpy(EntryPath, PhoneEdBuf);
    TrimRight(EntryName);
    TrimRight(EntryPhone);
    TrimRight(EntryPath);
    if (!EntryName[0] && !EntryPhone[0])
        PhoneEdFlag4 = 1;
    EditPort = PhoneEdValue3;
    EditBaud = PhoneEdValue2;
    EditBits = PhoneEdFlag7;
    EditStops = PhoneEdFlag6;
    EditParity = PhoneEdFlag5;
    PhoneEdFlag = PhoneEdFlag3;
    PhoneEdFlag2 = PhoneEdCtrl;
    PhoneEdLabel7Ptr = PhoneEdValue[EditPort];
    switch (EditBaud) {
    case 300L:
        PhoneEdLabel8Ptr = MenuLabel274Ptr;
        break;
    case 1200L:
        PhoneEdLabel8Ptr = MenuLabel275Ptr;
        break;
    case 2400L:
        PhoneEdLabel8Ptr = MenuLabel276Ptr;
        break;
    case 4800L:
        PhoneEdLabel8Ptr = MenuLabel277Ptr;
        break;
    case 9600L:
        PhoneEdLabel8Ptr = MenuLabel278Ptr;
        break;
    case 19200L:
        PhoneEdLabel8Ptr = MenuLabel279Ptr;
        break;
    case 38400L:
        PhoneEdLabel8Ptr = MenuLabel280Ptr;
        break;
    case 57600L:
        PhoneEdLabel8Ptr = MenuLabel281Ptr;
        break;
    case 115200L:
        PhoneEdLabel8Ptr = MenuLabel282Ptr;
        break;
    }
    switch (EditBits) {
    case 8:
        PhoneEdLabel9Ptr = MenuLabel292Ptr;
        break;
    case 7:
        PhoneEdLabel9Ptr = MenuLabel293Ptr;
        break;
    }
    PhoneEdLabel10Ptr = MenuLabel296Ptr[EditParity];
    switch (EditStops) {
    case 1:
        PhoneEdLabel7Ptr2 = MenuLabel264Ptr2;
        break;
    case 2:
        PhoneEdLabel7Ptr2 = MenuLabel265Ptr2;
        break;
    }
    PhoneEdLabel7Ptr3 = MenuLabel305Ptr[PhoneEdFlag];
    PhoneEdLabel11Ptr = MenuLabel305Ptr2[PhoneEdFlag2];
    if (PhoneEdFlag4)
        PhoneEdModemState = 1;
}
