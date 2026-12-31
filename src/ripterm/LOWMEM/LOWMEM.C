/* Memory warning. */

extern char LowmemFmtNotEnoughMemorySLd[];
extern char LowmemFmtNotEnoughMemorySWa[];
extern long far coreleft();
extern int far Message();

void far LowMemory(long data, long value)
{
    long offset;

    offset = coreleft();
    if (!data) {
        Message(321, LowmemFmtNotEnoughMemorySLd, value, offset);
    } else {
        Message(322, LowmemFmtNotEnoughMemorySWa, value, data, offset);
    }
}
