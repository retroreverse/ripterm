/* Put entry. */

extern char EntryPath[];
extern char EntryName[];
extern char EntryPhone[];
extern char PhoneEdModemState;
extern char PhoneEdFlag2;
extern char PhoneEdFlag;
extern char EditParity;
extern char EditStops;
extern char EditBits;
extern long EditBaud;
extern int EditPort;
extern char PhoneEdBuf3[];
extern char PhoneEdBuf2[];
extern int PhoneEdValue3;
extern long PhoneEdValue2;
extern char PhoneEdFlag7;
extern char PhoneEdFlag6;
extern char PhoneEdFlag5;
extern char PhoneEdBuf[];
extern char PhoneEdFlag4;
extern char PhoneEdFlag3;
extern char PhoneEdCtrl;
extern int far movmem();
extern int far strcpy();

void far PutEntry(long entry)
{
    strcpy(PhoneEdBuf3, EntryName);
    strcpy(PhoneEdBuf2, EntryPhone);
    strcpy(PhoneEdBuf, EntryPath);
    PhoneEdValue3 = EditPort;
    PhoneEdValue2 = EditBaud;
    PhoneEdFlag7 = EditBits;
    PhoneEdFlag6 = EditStops;
    PhoneEdFlag5 = EditParity;
    PhoneEdFlag3 = PhoneEdFlag;
    PhoneEdCtrl = PhoneEdFlag2;
    PhoneEdFlag4 = PhoneEdModemState;
    if (entry) {
        movmem(PhoneEdBuf3, entry, 100);
    }
}
