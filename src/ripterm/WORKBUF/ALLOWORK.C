/* Shared work space. */

extern long WorkBuf;  /* Working buffer used by AboutPanel */
extern long far malloc();

/* Allocate work. Calls malloc. */
int far AllocWork(int size)
{
    if (!(WorkBuf = malloc(size))) {
        return 0;
    }
    return 1;
}
