/* Database open index. */

typedef struct {
    char pad[0x18];
    char far *path;
} DbFile;

typedef struct {
    char head[4];
    int hasIndex;
    char far *name;
    void far *ixHandle;
    DbFile far *db;
} DbIndex;

extern int DbError;

void far * far malloc(unsigned size);
DbIndex far * far DbNewIndex(void);
int far DbParseSpec(DbFile far *db, char far *spec, int mode,
                    DbIndex far *index);
int far DbCompare(void);
void far * far IxOpen(char far *path, int (far *cmp)(void));
char far * far strcpy(char far *dst, const char far *src);
unsigned int far strlen(const char far *s);

DbIndex far * far DbOpenIndex(DbFile far *db, char far *spec, int mode,
                              int hasIndex)
{
    DbIndex far *index;
    char far *name;

    if ((index = DbNewIndex()) == 0)
        return 0;
    name = spec + 1;
    if ((index->name = (char far *)malloc(strlen(name) + 1)) == 0) {
        DbError = 5;
        return 0;
    }
    strcpy(index->name, name);
    index->hasIndex = hasIndex;
    if (index->hasIndex == 0) {
        index->ixHandle = 0;
    } else {
        if ((index->ixHandle = IxOpen(db->path, DbCompare)) == 0) {
            DbError = 9;
            return 0;
        }
    }
    index->db = db;
    if (DbParseSpec(db, spec, mode, index) != 1)
        return 0;
    return index;
}
