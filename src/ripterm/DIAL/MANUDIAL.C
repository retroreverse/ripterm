/* Manual dial. */

extern int TransferValue;
extern char ManualDialBuf[];
extern char DialTxtDialWhatNumberTild[];
extern char PhoneEntry[];
extern char DialPhone[];
extern int far strcpy();
extern int far TrimRight();
extern int far TrimLeft();
extern int far Prompt();
extern int far ClearEntry();

int far Dial() { }
int far SystemDir() { }

void far ManualDial(void)
{
    TransferValue = 1;
    ClearEntry();
    if (Prompt(50, 40, ManualDialBuf, 24, DialTxtDialWhatNumberTild, 9)) {
        TrimLeft(ManualDialBuf);
        TrimRight(ManualDialBuf);
        if ((*(char *)ManualDialBuf) != 0 && SystemDir()) {
            strcpy(DialPhone, ManualDialBuf);
            Dial(PhoneEntry, -1);
        }
    }
}
