/* Phone end. */

extern int FirstEntry;
extern int far KeyClick();

int far ShowRows() { }
int far LoadPage() { }

void far PhoneEnd(long entry)
{
    if (FirstEntry < 90) {
        FirstEntry = 90;
        LoadPage();
        ShowRows(entry);
    } else {
        KeyClick();
    }
}
