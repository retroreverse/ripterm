/* Edit entries. */

extern int FirstEntry;
extern char TermTxt250[];
extern char PhoneTxtSelectWhichEntrySE[];
extern char PhoneEntry[];
extern int far ShowMouse();
extern int far HideMouse();
extern int far Message();
extern int far ShowButton();
extern int far ReadEntry();
extern int far WriteEntry();
extern int far EditEntry();

int far CountMarked() { }
int far MarkedEntry() { }
int far FormatEntry() { }

void far EditEntries(long entry)
{
    int i, pos;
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
