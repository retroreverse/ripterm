/* Print directory. */

extern char far *HostBuffer;  /* Host buffer shared across routines */
extern int PrintListMode;  /* Shared by PrintDirectory and PrintEntry */
extern char PhoneioTxtPrintFileOrPrinter[];  /* Display text for PrintDirectory */
extern char PhoneioTxtFile[];  /* Display text for PrintDirectory */
extern char PhoneioTxtPrinter[];  /* Display text for PrintDirectory */
extern char PhoneioTxtPrintWhatFile[];  /* Display text for PrintDirectory */
extern char PhoneioTxtPrintTableDetailed[];  /* Display text for PrintDirectory */
extern char PhoneioTxtDetail[];  /* Display text for PrintDirectory */
extern char PhoneioTxtTable[];  /* Display text for PrintDirectory */
extern char PrintDirectoryData[];  /* Referenced by PrintDirectory */
extern char PhoneioTxtPrinting[];  /* Display text for PrintDirectory */
extern char PhoneioTxtSaving[];  /* Display text for PrintDirectory */
extern char PhoneioTxtY[];  /* Display text for CopyEntries */
extern char PhoneioTxtIes[];  /* Display text for CopyEntries */
extern char PhoneioTxtOneMomentPlease[];  /* Display text for CopyEntries */
extern char PhoneioTxtBaudComComLastMod[];  /* Display text for PrintDirectory */
extern char PhoneioTxtHostNameHostPhoneN[];  /* Display text for PrintDirectory */
extern char PhoneEntry[];  /* Phone entry shared across routines */
extern int far bioskey();
extern int far setmem(char far *, int, char);
extern int far sleep();
extern int far sprintf();
extern int far strcat();
extern int far PrintChar();
extern int far Question();
extern int far Prompt();
extern long far Notice();
extern int far CloseWindow();
extern int far CheckPrinter();
extern int far CountMarked();
extern int far MarkedEntry();
extern int far MarkEntry();
extern int far ShowRows();
extern int far ListingChar();
extern int far EntryUsed();
extern int far ReadEntry();

/* Local call target for BCC. The object joiner resolves OpenListing in its own module. */
int far OpenListing() { }
/* Local call target for BCC. The object joiner resolves CloseListing in its own module. */
int far CloseListing() { }
/* Local call target for BCC. The object joiner resolves PrintEntry in its own module. */
int far PrintEntry() { }
/* Local call target for BCC. The object joiner resolves ListingText in its own module. */
int far ListingText() { }

/* Print directory. Uses CountMarked and ShowRows. */
void far PrintDirectory(long entry)
{
    int value, j;  /* Result from Question */
    int temp;
    long offset;  /* Local copy of ListingChar */
    int temp2;
    long offset2;  /* Result from Notice */
    char buf[62];  /* Passed to OpenListing */
    char buf2[80];  /* Passed to sprintf */

    (*(char *)buf) = 0;
    PrintListMode = 1;
    temp = CountMarked();
    sprintf(buf2, PhoneioTxtPrintFileOrPrinter);
    value = Question(38, 60, buf2, PhoneioTxtFile, PhoneioTxtPrinter, 33, 25,
        1, 525);
    if (value != (-1)) {
        if (!value) {
            do {
                if (!(Prompt(50, 40, buf, 60, PhoneioTxtPrintWhatFile, 526))) {
                    return;
                }
            } while (!(OpenListing(buf)));
            offset = ListingChar;
        } else {
            if (!(CheckPrinter())) {
                return;
            }
            offset = PrintChar;
        }
        PrintListMode = Question(38, 60, PhoneioTxtPrintTableDetailed,
            PhoneioTxtDetail, PhoneioTxtTable, 32, 20, 1, 527);
        if (PrintListMode != (-1)) {
            sprintf(buf2, PrintDirectoryData, (value ? PhoneioTxtPrinting :
                PhoneioTxtSaving), (temp == 1 ? PhoneioTxtY : PhoneioTxtIes));
            offset2 = Notice(0, 7, 0, 1, 60, 60, buf2,
                PhoneioTxtOneMomentPlease);
            while (bioskey(1)) {
                bioskey(0);
            }
            if (PrintListMode) {
                setmem(HostBuffer, 43, (char)32);
                (*(char far *)(HostBuffer + 43)) = 0;
                strcat(HostBuffer, PhoneioTxtBaudComComLastMod);
                if (!(ListingText(HostBuffer, value))) {
                    goto check2;
                }
                sprintf(HostBuffer, PhoneioTxtHostNameHostPhoneN);
                if (!(ListingText(HostBuffer, value))) {
                    goto check2;
                }
                setmem(HostBuffer, 79, (char)61);
                (*(char far *)(HostBuffer + 79)) = 10;
                (*(char far *)(HostBuffer + 80)) = 0;
                if (!(ListingText(HostBuffer, value))) {
                    goto check2;
                }
            }
            if (temp) {
                j = 0;
                if (j < temp) {
                    do {
                        temp2 = MarkedEntry(j);
                        if (!(ReadEntry(temp2, PhoneEntry)) ||
                            (!(EntryUsed(PhoneEntry)) && !(PrintEntry(offset,
                            PhoneEntry)))) {
                            goto check;
                        }
                        j++;
                    } while (j < temp);
                }
            } else {
                j = 0;
                do {
                    if (!(ReadEntry(j, PhoneEntry)) ||
                        (!(EntryUsed(PhoneEntry)) && !(PrintEntry(offset,
                        PhoneEntry)))) {
                        break;
                    }
                    j++;
                } while (j < 100);
            }
        check:;
            if (value == 1) {
                PrintChar(12);
            }
        check2:;
            if (!value) {
                sleep(1);
                CloseListing();
            }
            CloseWindow(offset2);
            if (temp) {
                MarkEntry();
                ShowRows(entry);
            }
        }
    }
}
