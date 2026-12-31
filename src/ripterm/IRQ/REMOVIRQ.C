/* Remove IRQ. */

extern char far IrqTable[];
extern char far RemoveIrqValue[];
extern char far RemoveIrqValue2[];
extern char far RemoveIrqValue3[];
extern char far IrqVector[];
extern char far RemoveIrqValue4[];
extern char far RemoveIrqValue5[];
extern char far RemoveIrqValue6[];
extern char far RemoveIrqValue7[];
extern int far int86x();
extern int far memset();
extern int far PortIn();
extern int far PortOut();

int far RemoveIrq(int value)
{
    int i, pos;
    char buf[8];
    char regs[16];

    i = 0;
    do {
        if ((*(int *)&IrqVector[i * 42]) == value) {
            if ((*(long *)&RemoveIrqValue3[i * 42])) {
                ((int (far *)())(*(long *)&RemoveIrqValue3[i * 42]))((*(long
                    *)&RemoveIrqValue2[i * 42]));
            }
            (*(int *)&IrqVector[i * 42]) = 0;
            (*(char *)regs) = ((char)value);
            (*(char *)(regs + 1)) = 37;
            memset(buf, 0, 8);
            (*(int *)(buf + 6)) = (*(int *)&RemoveIrqValue[i * 42]);
            (*(int *)(regs + 6)) = (*(int *)&IrqTable[i * 42]);
            int86x(33, regs, regs, buf);
            if ((*(int *)&RemoveIrqValue6[i * 42])) {
                pos = PortIn((*(int *)&RemoveIrqValue6[i * 42]) + 1);
                pos &= ~(*(int *)&RemoveIrqValue7[i * 42]);
                pos |= (*(int *)&RemoveIrqValue4[i * 42]);
                PortOut((*(int *)&RemoveIrqValue6[i * 42]) + 1, pos);
            } else {
                if ((*(int *)&RemoveIrqValue5[i * 42])) {
                    pos = PortIn((*(int *)&RemoveIrqValue5[i * 42]) + 1);
                    pos &= ~(*(int *)&RemoveIrqValue7[i * 42]);
                    pos |= (*(int *)&RemoveIrqValue4[i * 42]);
                    PortOut((*(int *)&RemoveIrqValue5[i * 42]) + 1, pos);
                }
            }
            return 0;
        }
        i++;
    } while (i < 8);
    return -38;
}
