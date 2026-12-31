/* Set transfer key. */

extern long XferKeyHook;  /* Shared by AbortXfer and SetXferKey */

/* Set transfer key hook to port. */
void far SetXferKey(long port)
{
    XferKeyHook = port;
}
