/* Clear rows. */

extern char PhoneFlag[];  /* Shared by ClearRows and EraseEntries */

/* Local call target for BCC. The object joiner resolves SetPhoneRow in its own module. */
int far SetPhoneRow() { }

/* Clear rows. Calls SetPhoneRow. */
void far ClearRows(void)
{
    int i;

    i = 1;
    while (i <= 10) {
        SetPhoneRow(i, PhoneFlag);
        i++;
    }
}
