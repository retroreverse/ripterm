/* Read a slot from the open phone directory. */

extern int PhoneHandle;

int far ReadPhone() { }

void far ReadEntry(long slot, int entry)
{
    ReadPhone(PhoneHandle, slot, entry);
}
