/* Hayes commands and responses. */

extern char HayesLabel1[11];  /* Hayes label 1 */
int ReplyTime = 0;  /* Shared by SetModemTime and SetReplyTime */
int AtCommandValue = 0;  /* At command value */
char far *ReplyLimit = (char far *)&HayesLabel1;  /* Shared by AtCommand and SetReplyTime */
int ReplyHook = 0;  /* Shared by ReadReply and SetReplyHook */
int ReadReplyValue = 0;  /* Referenced by ReadReply */
int CancelKey = -1;  /* Shared by CheckCancel and SetCancelKey */
char HayesTxtAtz[4] = "ATZ";  /* Display text for ModemReset */
char HayesTxtAts[4] = "ATS";  /* Display text for SetRegister */
char HayesTxtEqual[2] = "=";  /* Display text for SetRegister */
char HayesTxtAto[4] = "ATO";  /* Display text for GoOnline */
char HayesTxtAtdp[5] = "ATDP";  /* Display text for DialNumber */
char HayesTxtAtdt[5] = "ATDT";  /* Display text for DialNumber */
char HayesTxtAtd[4] = "ATD";  /* Display text for DialNumber */
char HayesTxtText[3] = "A/";  /* Display text for Redial */
char HayesTxtAtdp2[5] = "ATDP";  /* Display text for DialReverse */
char HayesTxtAtdt2[5] = "ATDT";  /* Display text for DialReverse */
char HayesTxtAtd2[4] = "ATD";  /* Display text for DialReverse */
char HayesTxtR[2] = "R";  /* Display text for DialReverse */
char HayesTxtAtdp3[5] = "ATDP";  /* Display text for DialCommand */
char HayesTxtAtdt3[5] = "ATDT";  /* Display text for DialCommand */
char HayesTxtAtd3[4] = "ATD";  /* Display text for DialCommand */
char HayesTxtSemi[2] = ";";  /* Display text for DialCommand */
char HayesTxtAta[4] = "ATA";  /* Display text for Answer */
char HayesTxtAtc[4] = "ATC";  /* Display text for AtCarrier */
char HayesTxtAte[4] = "ATE";  /* Display text for AtEcho */
char HayesTxtAtf[4] = "ATF";  /* Display text for AtDuplex */
char HayesTxtAth[4] = "ATH";  /* Display text for AtHook */
char HayesTxtAtm[4] = "ATM";  /* Display text for AtSpeaker */
char HayesTxtAtq[4] = "ATQ";  /* Display text for AtQuiet */
char HayesTxtAtx[4] = "ATX";  /* Display text for AtResult */
char HayesTxtAtv[4] = "ATV";  /* Display text for AtVerbose */
char HayesLabel1[11] = "OK\000ATS\000?";  /* Hayes label 1 */
