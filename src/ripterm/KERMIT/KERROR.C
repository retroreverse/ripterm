/* Kermit error. */

extern char KEmpty[];
extern int far EndXfer();

int far KPutPacket(char far * transfer, char kind, int length, char far *
    data) { }

void far KError(char far *transfer)
{
    if ((*(int far *)(transfer + 48)) && (*(long far *)(transfer + 32))) {
        KPutPacket(transfer, (char)69, 0, KEmpty);
    }
    EndXfer(transfer);
}
