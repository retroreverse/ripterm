/* Init modem. */

extern char ModemInit[];  /* Modem initialize shared across routines */
extern int TransferValue;  /* Transfer value shared across routines */
extern int far SendControl();
extern long far FoldReply();

/* Initialize modem. Calls SendControl and FoldReply. */
void far InitModem(void)
{
    TransferValue = 1;
    SendControl(FoldReply(ModemInit));
}
