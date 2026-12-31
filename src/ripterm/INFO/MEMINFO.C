/* Report free heap and disk space. */

#include <alloc.h>
#include <dir.h>
#include <dos.h>

extern char InfoFmtMemorySBytesDiskS[], InfoTxtUnknown[];  /* Used together in MemoryInfo */
extern char far * far CommaNumber();
extern void far Message();

/* Report free heap and disk space. Calls Message and CommaNumber. */
void far MemoryInfo(void)
{
    struct dfree disk;  /* Disk */

    getdfree(getdisk() + 1, &disk);
    Message(331, InfoFmtMemorySBytesDiskS, CommaNumber(coreleft()),
            disk.df_sclus == -1 ? InfoTxtUnknown :
            CommaNumber((long)disk.df_sclus *
                        ((long)disk.df_avail * disk.df_bsec)));
}
