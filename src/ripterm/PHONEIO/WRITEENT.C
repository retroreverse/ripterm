/* Update a slot in the open phone directory. */

extern int PhoneHandle;  /* Phone handle shared across routines */

/* Local call target for BCC. The object joiner resolves WritePhone in its own module. */
int far WritePhone() { }

/* Update a slot in the open phone directory. Calls WritePhone. */
void far WriteEntry(long slot, int entry)
{
    WritePhone(PhoneHandle, slot, entry);
}
