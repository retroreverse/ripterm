/* Show marks. */

extern char TermTxt250[];  /* Display text for EditEntries */
extern int PhoneData4;  /* Shared by PhoneBook and ShowMarks */
extern int far ShowMouse();
extern int far HideMouse();
extern int far ShowButton();

/* Show marks. Uses HideMouse and ShowMouse. */
void far ShowMarks(long entry, int slot)
{
    if (slot) {
        if (PhoneData4) {
            return;
        }
        PhoneData4 = 1;
    } else {
        if (!PhoneData4) {
            return;
        }
        PhoneData4 = 0;
    }
    HideMouse();
    ShowButton(entry, 21, TermTxt250);
    ShowMouse();
}
