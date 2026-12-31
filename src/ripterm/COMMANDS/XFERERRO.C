/* Display the send or receive error unless cancelled. */

extern char CommandsFmtSErrorS[], CommandsTxtReceive[], CommandsTxtSend[];  /* Used together in TransferError */
extern char far *far CallPortHook(int);
extern void far Message(int, char *, ...);

/* Display the send or receive error unless cancelled. Calls Message and CallPortHook. */
void far TransferError(int error, int receive)
{
    if (error != -605)
        Message(-1, CommandsFmtSErrorS,
                receive ? CommandsTxtReceive : CommandsTxtSend,
                CallPortHook(error));
}
