/* Set transfer key. */

extern long XferKeyHook;

void far SetXferKey(long port)
{
    XferKeyHook = port;
}
