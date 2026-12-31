/* Listing char. */

extern char PhoneioTxtErrorWritingFile[];
extern long ListingFile;
extern int far fputc();
extern int far Message();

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
