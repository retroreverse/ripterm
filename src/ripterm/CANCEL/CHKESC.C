/* Scan for the cancel key while a transfer is running. */

extern int CancelKey;
extern int far ReadKey();
extern int far KeyReady();

int far CheckCancel(void)
{
    int temp;

    if (CancelKey != (-1)) {
        while (KeyReady()) {
            temp = ReadKey();
            if (temp == CancelKey) {
                return -16;
            }
        }
    }
    return 0;
}
