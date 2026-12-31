/* DOS environment test. */

char DosEnvironmentBuf[422];  /* DOS environment buffer */
int DosEnvironmentValue;  /* Referenced by DosEnvironment */
typedef struct {
    int handle;  /* Resource handle */
    char wild[4], here[2], parent[3], root[3];  /* Wild, Here, Parent, Root */
} DirectorySearch;

DirectorySearch DosEnvironmentData = { -1, "*.*", ".", "..", "\\" };  /* Referenced by DosEnvironment */
