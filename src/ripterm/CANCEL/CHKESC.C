/* Scan for the cancel key while a transfer is running. */

extern int CancelKey;  /* Shared by CheckCancel and SetCancelKey */
extern int far ReadKey();
extern int far KeyReady();

/* Scan for the cancel key while a transfer is running. Calls KeyReady and ReadKey. */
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
