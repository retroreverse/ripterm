/* Clear rows. */

extern char PhoneFlag[];

int far SetPhoneRow() { }

void far ClearRows(void)
{
    int i;

    i = 1;
    while (i <= 10) {
        SetPhoneRow(i, PhoneFlag);
        i++;
    }
}
