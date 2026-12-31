/* Find IRQ. */

extern char far IrqTable[];
extern char far IrqVector[];

long far FindIrq(int vector)
{
    int i;

    i = 0;
    do {
        if ((*(int *)&IrqVector[i * 42]) == vector) {
            return &IrqTable[i * 42];
        }
        i++;
    } while (i < 8);
    return 0L;
}
