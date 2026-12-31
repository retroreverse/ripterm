/* Read a slot from the open phone directory. */

extern int PhoneHandle;  /* Phone handle shared across routines */

/* Local call target for BCC. The object joiner resolves ReadPhone in its own module. */
int far ReadPhone() { }

/* Read a slot from the open phone directory. Calls ReadPhone. */
void far ReadEntry(long slot, int entry)
{
    ReadPhone(PhoneHandle, slot, entry);
}
