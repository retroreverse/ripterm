/* Set cancel key. */

extern int CancelKey;  /* Shared by CheckCancel and SetCancelKey */

/* Set cancel key to key. */
void far SetCancelKey(int key)
{
    CancelKey = key;
}
