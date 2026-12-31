/* Phone format. */

extern char PhoneDetail;  /* Phone detail shared across routines */

/* Local call target for BCC. The object joiner resolves ShowRows in its own module. */
int far ShowRows() { }
/* Local call target for BCC. The object joiner resolves LoadPage in its own module. */
int far LoadPage() { }

/* Format phone. Calls LoadPage and ShowRows. */
void far PhoneFormat(long entry)
{
    PhoneDetail = (char)(!PhoneDetail);
    LoadPage();
    ShowRows(entry);
}
