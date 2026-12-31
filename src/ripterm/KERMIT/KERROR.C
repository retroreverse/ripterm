/* Kermit error. */

extern char KEmpty[];  /* K empty shared across routines */
extern int far EndXfer();

/* Local call target for BCC. The object joiner resolves KPutPacket in its own module. */
int far KPutPacket(char far * transfer, char kind, int length, char far *
    data) { }

/* Handle the Kermit error step. Calls KPutPacket and EndXfer. */
void far KError(char far *transfer)
{
    if ((*(int far *)(transfer + 48)) && (*(long far *)(transfer + 32))) {
        KPutPacket(transfer, (char)69, 0, KEmpty);
    }
    EndXfer(transfer);
}
