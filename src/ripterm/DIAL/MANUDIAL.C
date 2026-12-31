/* Manual dial. */

extern int TransferValue;  /* Transfer value shared across routines */
extern char ManualDialBuf[];  /* Working buffer used by ManualDial */
extern char DialTxtDialWhatNumberTild[];  /* Display text for ManualDial */
extern char PhoneEntry[];  /* Phone entry shared across routines */
extern char DialPhone[];  /* Referenced by ManualDial */
extern int far strcpy();
extern int far TrimRight();
extern int far TrimLeft();
extern int far Prompt();
extern int far ClearEntry();

/* Local call target for BCC. The object joiner resolves Dial in its own module. */
int far Dial() { }
/* Local call target for BCC. The object joiner resolves SystemDir in its own module. */
int far SystemDir() { }

/* Handle manual dial. Uses ClearEntry and Dial. */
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
