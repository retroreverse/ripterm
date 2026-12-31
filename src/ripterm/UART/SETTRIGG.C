/* Set trigger. */

extern int TriggerLevel;  /* Shared by BindUart and SetTrigger */

/* Set trigger level to level. */
void far SetTrigger(int level)
{
    TriggerLevel = level;
}
