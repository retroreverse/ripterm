/* Index name. */

extern char DbfilesTxtIdx[];  /* Display text for IndexName */
extern int far FileSuffix();
extern long far FullPath();

/* Determine the index name. Calls FullPath and FileSuffix. */
long far IndexName(long path, long name, int limit)
{
    if (!(FullPath(path, name, limit))) {
        return 0L;
    }
    FileSuffix(name, DbfilesTxtIdx);
    return name;
}
