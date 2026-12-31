/* Database name. */

extern char DbfilesTxtDb[];
extern int far FileSuffix();
extern long far FullPath();

long far DbName(long path, long name, int limit)
{
    if (!(FullPath(path, name, limit))) {
        return 0L;
    }
    FileSuffix(name, DbfilesTxtDb);
    return name;
}
