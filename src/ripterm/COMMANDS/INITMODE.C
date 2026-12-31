/* Init modem. */

extern char ModemInit[];
extern int TransferValue;
extern int far SendControl();
extern long far FoldReply();

void far InitModem(void)
{
    TransferValue = 1;
    SendControl(FoldReply(ModemInit));
}
