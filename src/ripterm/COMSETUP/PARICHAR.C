/* Get the parity letter for the status line. */

/* Get the parity letter for the status line. Called by StartPort. */
int far ParityChar(int parity)
{
    switch (parity) {
    case 0:
        return 'N';
    case 1:
        return 'O';
    case 2:
        return 'E';
    default:
        return 'N';
    }
}
