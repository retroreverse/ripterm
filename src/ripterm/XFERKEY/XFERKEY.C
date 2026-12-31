/* Transfer key. */

extern int far PutTimed();
extern int far TestCarrier();
extern int far ReadKey();
extern int far KeyReady();

int far XferKey(char far *transfer)
{
    int value;

    while (KeyReady()) {
        value = ReadKey();
        if ((*(int far *)(transfer + 44)) == value) {
            return -605;
        }
        if ((*(char far *)(transfer + 64)) == 6 && !(*(signed char far
            *)(transfer + 65))) {
            PutTimed(transfer, value);
        }
    }
    if ((*(int far *)(transfer + 56)) && !(TestCarrier((*(long far
        *)(transfer + 40))))) {
        return -618;
    }
    return 0;
}
