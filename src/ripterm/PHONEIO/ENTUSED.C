/* Check the phone record for a name, number or directory. */

extern int far strlen();
extern int far TrimRight();

/* Check the phone record for a name, number or directory. Calls TrimRight. */
int far EntryUsed(char far *entry)
{
    TrimRight(entry);
    TrimRight(entry + 25);
    TrimRight(entry + 59);
    if (strlen(entry) || strlen(entry + 25) || strlen(entry + 59)) {
        return 0;
    }
    return 1;
}
