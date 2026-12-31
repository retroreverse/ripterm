/* Index name. */

extern char DbfilesTxtIdx[];
extern int far FileSuffix();
extern long far FullPath();

long far IndexName(long path, long name, int limit)
{
    if (!(FullPath(path, name, limit))) {
        return 0L;
    }
    FileSuffix(name, DbfilesTxtIdx);
    return name;
}
