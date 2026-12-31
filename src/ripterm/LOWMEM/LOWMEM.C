/* Memory warning. */

extern char LowmemFmtNotEnoughMemorySLd[];  /* Format template for LowMemory */
extern char LowmemFmtNotEnoughMemorySWa[];  /* Format template for LowMemory */
extern long far coreleft();
extern int far Message();

/* Handle low memory. Calls Message. */
void far LowMemory(long data, long value)
{
    long offset;  /* Result from coreleft */

    offset = coreleft();
    if (!data) {
        Message(321, LowmemFmtNotEnoughMemorySLd, value, offset);
    } else {
        Message(322, LowmemFmtNotEnoughMemorySWa, value, data, offset);
    }
}
