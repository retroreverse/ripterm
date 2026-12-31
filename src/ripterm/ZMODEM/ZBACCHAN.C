/* ZMODEM back channel. */

extern char ZTxtBackchannelBacktal[];  /* Display text for ZBackChannel */
extern char ZTxtBackchannelExceede[];  /* Display text for ZBackChannel */
extern char ZTxtBackchannelGarbage[];  /* Display text for ZBackChannel */
extern int far XferLog();
extern int far GetTimed();
extern int far ZPutData(char far *, int, char);

/* Handle the ZMODEM back channel step. Uses GetTimed and ZPutData. */
int far ZBackChannel(char far *transfer)
{
    int value;  /* Result from GetTimed */

    while ((value = GetTimed((*(long far *)(transfer + 40)), 70L)) >= 0) {
        if (value == 24 || value == 42) {
            XferLog(transfer, ZTxtBackchannelBacktal);
        doZPutData:;
            ZPutData(transfer, 0, (char)104);
            return 1;
        }
        if (value != 17 && value != 19) {
            if (((*(int far *)(transfer + 69))++) > 100) {
                XferLog(transfer, ZTxtBackchannelExceede);
                goto doZPutData;
            }
            if ((((*(int far *)(transfer + 69))++) % 16) == 1) {
                XferLog(transfer, ZTxtBackchannelGarbage);
            }
        }
    }
    return 0;
}
