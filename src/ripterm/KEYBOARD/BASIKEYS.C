/* Basic keys. */

extern int ExtendedKeys;  /* Shared by BasicKeys and InitKeys */

/* Clear extended keys. */
void far BasicKeys(void)
{
    ExtendedKeys = 0;
}
