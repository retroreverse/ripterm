/* Erase entries. */

extern long HostBuffer;
extern int PhoneHandle;
extern char PhoneFlag[];
extern char PhoneFmtEraseSselectedEntr[];
extern char PhoneFmtD2[];
extern char PhoneTxtY[];
extern char PhoneTxtIes[];
extern char PhoneTxtAreYouAbsolutelySu[];
extern char PhoneFmtErasingDDialingDir[];
extern char PhoneTxtOneMomentPlease[];
extern char PhoneFmtCantSeekRecordD[];
extern char PhoneFmtCouldNotReadEntryD[];
extern char PhoneFmtCouldNotWriteEntry[];
extern char PhoneEntry[];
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

int far CountMarked() { }
int far MarkedEntry() { }
int far MarkEntry() { }
int far ShowRows() { }
int far NoSelection() { }
int far LoadPage() { }

void far EraseEntries(long entry)
{
    int value, pos;
    int temp;
    long offset;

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
