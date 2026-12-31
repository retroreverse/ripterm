/* Report free heap and disk space. */

#include <alloc.h>
#include <dir.h>
#include <dos.h>

extern char InfoFmtMemorySBytesDiskS[], InfoTxtUnknown[];
extern char far * far CommaNumber();
extern void far Message();

void far MemoryInfo(void)
{
    struct dfree disk;

    getdfree(getdisk() + 1, &disk);
    Message(331, InfoFmtMemorySBytesDiskS, CommaNumber(coreleft()),
            disk.df_sclus == -1 ? InfoTxtUnknown :
            CommaNumber((long)disk.df_sclus *
                        ((long)disk.df_avail * disk.df_bsec)));
}
