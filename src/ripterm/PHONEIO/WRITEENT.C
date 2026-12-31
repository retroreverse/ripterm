/* Update a slot in the open phone directory. */

extern int PhoneHandle;

int far WritePhone() { }

void far WriteEntry(long slot, int entry)
{
    WritePhone(PhoneHandle, slot, entry);
}
