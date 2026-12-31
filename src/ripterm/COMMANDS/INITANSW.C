/* Init answer. */

extern char ModemAnswer[];
extern int TransferValue;
extern int far SendControl();
extern long far FoldReply();

void far InitAnswer(void)
{
    TransferValue = 1;
    SendControl(FoldReply(ModemAnswer));
}
