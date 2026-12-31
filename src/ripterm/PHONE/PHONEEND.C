/* Phone end. */

extern int FirstEntry;  /* First entry shared across routines */
extern int far KeyClick();

/* Local call target for BCC. The object joiner resolves ShowRows in its own module. */
int far ShowRows() { }
/* Local call target for BCC. The object joiner resolves LoadPage in its own module. */
int far LoadPage() { }

/* End phone. Uses LoadPage and KeyClick. */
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
