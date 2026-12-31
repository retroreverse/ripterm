/* Edit entries. */

extern int FirstEntry;  /* First entry shared across routines */
extern char TermTxt250[];  /* Display text for EditEntries */
extern char PhoneTxtSelectWhichEntrySE[];  /* Display text for EditEntries */
extern char PhoneEntry[];  /* Phone entry shared across routines */
extern int far ShowMouse();
extern int far HideMouse();
extern int far Message();
extern int far ShowButton();
extern int far ReadEntry();
extern int far WriteEntry();
extern int far EditEntry();

/* Local call target for BCC. The object joiner resolves CountMarked in its own module. */
int far CountMarked() { }
/* Local call target for BCC. The object joiner resolves MarkedEntry in its own module. */
int far MarkedEntry() { }
/* Local call target for BCC. The object joiner resolves FormatEntry in its own module. */
int far FormatEntry() { }

/* Edit entries. Uses CountMarked and ShowMouse. */
void far EditEntries(long entry)
{
    int i, pos;  /* Result from MarkedEntry */
    int temp;

    temp = CountMarked();
    if (!temp) {
        Message(-1, PhoneTxtSelectWhichEntrySE);
    } else {
        i = 0;
        for (; i < temp; i++) {
            pos = MarkedEntry(i);
            if (ReadEntry(pos, PhoneEntry) && EditEntry(entry, PhoneEntry)) {
                WriteEntry(pos, PhoneEntry);
                if (pos >= FirstEntry && (FirstEntry + 10) > pos) {
                    FormatEntry(pos - FirstEntry, PhoneEntry);
                    HideMouse();
                    ShowButton(entry, (pos - FirstEntry) + 1, TermTxt250);
                    ShowMouse();
                }
            }
        }
    }
}
