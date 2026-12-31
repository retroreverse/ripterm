/* Set FIFO. */

extern int FifoMode;  /* Shared by BindUart and SetFifo */

/* Set FIFO. */
int far SetFifo(int mode)
{
    switch (mode) {
    case 0:
    case 1:
    case 65:
    case 129:
    case 193:
        FifoMode = mode;
        return 0;
    }
    return -7;
}
