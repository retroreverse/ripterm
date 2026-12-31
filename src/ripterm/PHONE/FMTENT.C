/* Format entry. */

extern char PhoneDetail;
extern char far *MessageBuf;
extern int FirstEntry;
extern char PhoneValue2[];
extern char PhoneFmtD[];
extern char FormatEntryValue[];
extern char PhoneTxtBlank[];
extern char PhoneFmt3D2020S1515S6LdDCD[];
extern char PhoneFmt3D2020SCalls3Ld2S2[];
extern char PhoneFmt2D[];
extern char PhoneFmt02D[];
extern char PhoneTxtMod[];
extern char PhoneTxtSer[];
extern long WorkBuf;
extern int far setmem(char far *, int, char);
extern int far sprintf();
extern int far strncpy();
extern int far strupr();
extern long far Format();

void far FormatEntry(int entry, char far *slot)
{
    if ((*(int far *)(slot + 76))) {
        sprintf(MessageBuf, PhoneFmtD, (((*(int far *)(slot + 76)) >> 9) &
            127) + 1980);
    } else {
        sprintf(MessageBuf, FormatEntryValue);
    }
    if (PhoneDetail == 0) {
        sprintf(WorkBuf, PhoneFmt3D2020S1515S6LdDCD, (FirstEntry + entry) + 1,
            slot, slot + 25, (*(long far *)(slot + 52)), (*(signed char far
            *)(slot + 56)), ((*(char far *)(slot + 58)) == 0 ? 78 : ((*(char
            far *)(slot + 58)) == 1 ? 79 : 69)), (*(signed char far *)(slot +
            57)), (*(int far *)(slot + 50)));
    } else {
        strupr(slot + 59);
        sprintf(WorkBuf, PhoneFmt3D2020SCalls3Ld2S2, (FirstEntry + entry) + 1,
            slot, ((*(long far *)(slot + 72)) > 999L ? 999L : (*(long far
            *)(slot + 72))), ((*(int far *)(slot + 76)) ? Format(PhoneFmt2D,
            ((*(int far *)(slot + 76)) >> 5) & 15) : PhoneTxtBlank), ((*(int
            far *)(slot + 76)) ? Format(PhoneFmt02D, (*(int far *)(slot +
            76)) & 31) : PhoneTxtBlank), MessageBuf + 2, slot + 59, ((*(char
            far *)(slot + 80)) != 0 ? PhoneTxtMod : PhoneTxtSer));
    }
    setmem((char far *)(*(long *)&PhoneValue2[entry * 56]), 61, (char)0);
    strncpy((*(long *)&PhoneValue2[entry * 56]), WorkBuf, 60);
}
