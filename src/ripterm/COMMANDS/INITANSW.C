/* Init answer. */

extern char ModemAnswer[];  /* Modem answer shared across routines */
extern int TransferValue;  /* Transfer value shared across routines */
extern int far SendControl();
extern long far FoldReply();

/* Initialize answer. Calls SendControl and FoldReply. */
void far InitAnswer(void)
{
    TransferValue = 1;
    SendControl(FoldReply(ModemAnswer));
}
