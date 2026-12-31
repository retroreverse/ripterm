/* Listing char. */

extern char PhoneioTxtErrorWritingFile[];  /* Display text for ListingChar */
extern long ListingFile;  /* Listing file shared across routines */
extern int far fputc();
extern int far Message();

/* Determine the listing character. Calls Message. */
int far ListingChar(int entry)
{
    if (!ListingFile) {
        return 0;
    }
    if ((fputc(entry, ListingFile)) == (-1)) {
        Message(-1, PhoneioTxtErrorWritingFile);
        return 0;
    }
    return 1;
}
