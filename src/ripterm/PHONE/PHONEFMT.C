/* Phone format. */

extern char PhoneDetail;

int far ShowRows() { }
int far LoadPage() { }

void far PhoneFormat(long entry)
{
    PhoneDetail = (char)(!PhoneDetail);
    LoadPage();
    ShowRows(entry);
}
