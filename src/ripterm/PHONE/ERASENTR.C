/* Erase entries. */

extern long HostBuffer;  /* Host buffer shared across routines */
extern int PhoneHandle;  /* Phone handle shared across routines */
extern char PhoneFlag[];  /* Shared by ClearRows and EraseEntries */
extern char PhoneFmtEraseSselectedEntr[];  /* Format template for EraseEntries */
extern char PhoneFmtD2[];  /* Format template for EraseEntries */
extern char PhoneTxtY[];  /* Display text for EraseEntries */
extern char PhoneTxtIes[];  /* Display text for EraseEntries */
extern char PhoneTxtAreYouAbsolutelySu[];  /* Display text for EraseEntries */
extern char PhoneFmtErasingDDialingDir[];  /* Format template for EraseEntries */
extern char PhoneTxtOneMomentPlease[];  /* Display text for EraseEntries */
extern char PhoneFmtCantSeekRecordD[];  /* Format template for EraseEntries */
extern char PhoneFmtCouldNotReadEntryD[];  /* Format template for EraseEntries */
extern char PhoneFmtCouldNotWriteEntry[];  /* Format template for EraseEntries */
extern char PhoneEntry[];  /* Phone entry shared across routines */
extern long far lseek();
extern int far sprintf();
extern int far YesNo();
extern long far Format();
extern int far read();
extern int far write();
extern long far Notice();
extern int far CloseWindow();
extern int far ErrorBox();
extern int far ClearEntry();

/* Local call target for BCC. The object joiner resolves CountMarked in its own module. */
int far CountMarked() { }
/* Local call target for BCC. The object joiner resolves MarkedEntry in its own module. */
int far MarkedEntry() { }
/* Local call target for BCC. The object joiner resolves MarkEntry in its own module. */
int far MarkEntry() { }
/* Local call target for BCC. The object joiner resolves ShowRows in its own module. */
int far ShowRows() { }
/* Local call target for BCC. The object joiner resolves NoSelection in its own module. */
int far NoSelection() { }
/* Local call target for BCC. The object joiner resolves LoadPage in its own module. */
int far LoadPage() { }

/* Erase entries. Uses CountMarked and ShowRows. */
void far EraseEntries(long entry)
{
    int value, pos;  /* Result from CountMarked, Result from MarkedEntry */
    int temp;
    long offset;  /* Result from Notice */

    offset = 0L;
    if (!(value = CountMarked())) {
        NoSelection();
    } else {
        sprintf(HostBuffer, PhoneFmtEraseSselectedEntr, (value == 1 ?
            PhoneFlag : Format(PhoneFmtD2, value)), (value == 1 ? PhoneTxtY :
            PhoneTxtIes));
        if ((YesNo(75, 50, HostBuffer, 1, -1)) >= 1 && (value <= 1 ||
            (YesNo(125, 60, PhoneTxtAreYouAbsolutelySu, 1, -1)) >= 1)) {
            sprintf(HostBuffer, PhoneFmtErasingDDialingDir, value, (value ==
                1 ? PhoneTxtY : PhoneTxtIes));
            if (value > 1) {
                offset = Notice(0, 7, 0, 1, 60, 60, HostBuffer,
                    PhoneTxtOneMomentPlease);
            }
            temp = 0;
            while (temp < value) {
                pos = MarkedEntry(temp);
                if ((lseek(PhoneHandle, (100L * ((long)pos)), 0)) == (-1L)) {
                doErrorBox:;
                    ErrorBox(PhoneFmtCantSeekRecordD, pos);
                    break;
                }
                if ((read(PhoneHandle, PhoneEntry, 100)) == (-1)) {
                    ErrorBox(PhoneFmtCouldNotReadEntryD, pos);
                    break;
                }
                ClearEntry();
                if ((lseek(PhoneHandle, (100L * ((long)pos)), 0)) == (-1L)) {
                    goto doErrorBox;
                }
                if ((write(PhoneHandle, PhoneEntry, 100)) == (-1)) {
                    ErrorBox(PhoneFmtCouldNotWriteEntry, pos);
                    break;
                }
                temp++;
            }
            if (offset) {
                CloseWindow(offset);
            }
            MarkEntry();
            LoadPage();
            ShowRows(entry);
        }
    }
}
