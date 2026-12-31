/* Read check. */

extern int far WaitInput();
extern int far GetTimed();
extern int far SendNak();

/* Read check. Uses GetTimed and WaitInput. */
int far ReadCheck(char far *transfer)
{
    int value, j;  /* Result from GetTimed */

    value = GetTimed((*(long far *)(transfer + 40)), 1000L);
    if ((*(char far *)(transfer + 73)) != 0) {
        j = GetTimed((*(long far *)(transfer + 40)), 1000L);
    } else {
        j = 0;
    }
    if (value < 0 || j < 0) {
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
    (*(int far *)(transfer + 52)) = value;
    if ((*(char far *)(transfer + 73)) != 0) {
        (*(int far *)(transfer + 52)) <<= 8;
        (*(int far *)(transfer + 52)) += j;
    }
    return 1;
}
