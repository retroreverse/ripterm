/* DOS environment test. */

char DosEnvironmentBuf[422];
int DosEnvironmentValue;
typedef struct {
    int handle;
    char wild[4], here[2], parent[3], root[3];
} DirectorySearch;

DirectorySearch DosEnvironmentData = { -1, "*.*", ".", "..", "\\" };
