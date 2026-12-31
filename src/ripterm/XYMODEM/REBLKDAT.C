/* Read block data. */

extern int far WaitInput();
extern int far GetTimed();
extern int far SendNak();

int far ReadBlockData(char far *transfer)
{
    int i, pos;

    i = 0;
    while ((*(int far *)(transfer + 50)) > i) {
        pos = GetTimed((*(long far *)(transfer + 40)), 1000L);
        if (pos < 0) {
            if (!(SendNak(transfer))) {
                return 0;
            }
            if (!(WaitInput(transfer))) {
                return 0;
            }
            (*(int far *)(transfer + 60))++;
            (*(int far *)(transfer + 62))++;
            return 0;
        }
        (*(char far *)((*(char far * far *)(transfer + 32)) + i)) = (char)pos;
        i++;
    }
    return 1;
}
