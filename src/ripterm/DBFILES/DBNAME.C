/* Database name. */

extern char DbfilesTxtDb[];  /* Display text for DbName */
extern int far FileSuffix();
extern long far FullPath();

/* Handle name in the record database. Calls FullPath and FileSuffix. */
long far DbName(long path, long name, int limit)
{
    if (!(FullPath(path, name, limit))) {
        return 0L;
    }
    FileSuffix(name, DbfilesTxtDb);
    return name;
}
