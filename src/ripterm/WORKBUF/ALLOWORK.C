/* Shared work space. */

extern long WorkBuf;
extern long far malloc();

int far AllocWork(int size)
{
    if (!(WorkBuf = malloc(size))) {
        return 0;
    }
    return 1;
}
