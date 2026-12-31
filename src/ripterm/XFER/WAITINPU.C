/* Wait input. */

extern int far AbortXfer();
extern int far GetTimed();

/* Wait input. Calls AbortXfer and GetTimed. */
int far WaitInput(char far *transfer)
{
    do {
        if (AbortXfer(transfer)) {
            return 0;
        }
        do {
        } while ((((int (far *)())(*(long far *)((*(char far * far
            *)(transfer + 40)) + 18)))((*(long far *)(transfer + 40)))) >= 0);
    } while ((GetTimed((*(long far *)(transfer + 40)), 1000L)) > 0);
    return 1;
}
