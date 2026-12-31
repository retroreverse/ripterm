/* Tone time. */

int far SetRegister() { }

void far ToneTime(long port, int value)
{
    SetRegister(port, 11, value);
}
