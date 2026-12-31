/* Load a phone directory record into the edit dialog fields. */

#include <mem.h>
#include <string.h>

extern int PortNumber;
extern char Parity, StopBits, DataBits;
extern long BaudRate;
extern char EntryPath[], EntryName[], EntryPhone[];
extern char far *PhoneEdValue[];
extern char far *MenuLabel274Ptr, *MenuLabel275Ptr, *MenuLabel276Ptr;
extern char far *MenuLabel277Ptr, *MenuLabel278Ptr, *MenuLabel279Ptr;
extern char far *MenuLabel280Ptr, *MenuLabel281Ptr, *MenuLabel282Ptr;
extern char far *MenuLabel292Ptr, *MenuLabel293Ptr;
extern char far *MenuLabel296Ptr[];
extern char far *MenuLabel264Ptr2, *MenuLabel265Ptr2;
extern char far *MenuLabel305Ptr[];
extern char far *MenuLabel305Ptr2[];
extern char GetEntryCtrl[];
extern char far *PhoneEdLabel7Ptr, *PhoneEdLabel8Ptr, *PhoneEdLabel9Ptr;
extern char far *PhoneEdLabel10Ptr, *PhoneEdLabel7Ptr2, *PhoneEdLabel7Ptr3;
extern char far *PhoneEdLabel11Ptr;
extern char PhoneEdModemState, PhoneEdFlag2, PhoneEdFlag;
extern char EditParity, EditStops, EditBits;
extern long EditBaud;
extern int EditPort;
extern char PhoneEdBuf3[], PhoneEdBuf2[];
extern int PhoneEdValue3;
extern long PhoneEdValue2;
extern char PhoneEdFlag7, PhoneEdFlag6, PhoneEdFlag5;
extern char PhoneEdBuf[];
extern char PhoneEdFlag4, PhoneEdFlag3, PhoneEdCtrl;
extern void far TrimRight();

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
