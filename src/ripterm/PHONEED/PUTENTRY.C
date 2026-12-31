/* Put entry. */

extern char EntryPath[];  /* Shared by GetEntry and PutEntry */
extern char EntryName[];  /* Shared by GetEntry and PutEntry */
extern char EntryPhone[];  /* Shared by GetEntry and PutEntry */
extern char PhoneEdModemState;  /* Shared by GetEntry and PutEntry */
extern char PhoneEdFlag2;  /* Phone ed flag 2 shared across routines */
extern char PhoneEdFlag;  /* Phone ed flag shared across routines */
extern char EditParity;  /* Edit parity shared across routines */
extern char EditStops;  /* Edit stops shared across routines */
extern char EditBits;  /* Edit bits shared across routines */
extern long EditBaud;  /* Edit baud shared across routines */
extern int EditPort;  /* Edit port shared across routines */
extern char PhoneEdBuf3[];  /* Working buffer used by GetEntry */
extern char PhoneEdBuf2[];  /* Working buffer used by GetEntry */
extern int PhoneEdValue3;  /* Shared by GetEntry and PutEntry */
extern long PhoneEdValue2;  /* Shared by GetEntry and PutEntry */
extern char PhoneEdFlag7;  /* Shared by GetEntry and PutEntry */
extern char PhoneEdFlag6;  /* Shared by GetEntry and PutEntry */
extern char PhoneEdFlag5;  /* Shared by GetEntry and PutEntry */
extern char PhoneEdBuf[];  /* Working buffer used by GetEntry */
extern char PhoneEdFlag4;  /* Shared by GetEntry and PutEntry */
extern char PhoneEdFlag3;  /* Shared by GetEntry and PutEntry */
extern char PhoneEdCtrl;  /* Shared by GetEntry and PutEntry */
extern int far movmem();
extern int far strcpy();

/* Put entry. Calls strcpy and movmem. */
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
