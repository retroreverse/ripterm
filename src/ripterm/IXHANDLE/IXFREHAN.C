/* Index free handle. */

typedef struct IxHandle {
    struct IxHandle far *next;
} IxHandle;

extern IxHandle far *IxHandles;
extern int IxErrorSite;

void far farfree(void far *block);
int far IxValid(IxHandle far *handle);

int far IxFreeHandle(IxHandle far *handle)
{
    IxHandle far *cur;

    if (!IxValid(handle)) {
        IxErrorSite = 12;
        return -1;
    }
    if (IxHandles == handle) {
        IxHandles = handle->next;
    } else {
        for (cur = IxHandles; cur != 0; cur = cur->next) {
            if (cur->next != 0 && cur->next == handle) {
                cur->next = handle->next;
                break;
            }
        }
    }
    farfree(handle);
    return 1;
}
