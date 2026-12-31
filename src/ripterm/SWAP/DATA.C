/* Program swap and DOS execution. */

unsigned char SwapFlags = 0;  /* Swap flags */
int SwapHandle = 0;  /* Swap handle */
char SwapPath[66] = {0};                    /* temporary swap file */
typedef struct {
    char drive;  /* Drive */
    char path[65];  /* File path */
    char work[1040];  /* Work */
} SwapArea;

SwapArea SwapBuffer = { 0, "\\" };  /* Swap buffer */
unsigned char SwapState = 0;  /* Swap state */
unsigned char SwapMode = 0;  /* Swap mode */
typedef struct {
    char active;  /* Active */
    char emm[9], shell[9];  /* Emm, Shell */
    char work[6];  /* Work */
} SwapSettings;

SwapSettings SwapInfo = { 0, "EMMXXXX0", "COMSPEC=" };  /* Swap info */
int SwapSize = 0;  /* Swap size */
int SwapType = 0;  /* Swap type */
unsigned char SwapMethod = 0;  /* Swap method */
char SwapOrder[13] = {                      /* swap method masks */
    0, 1, 4, 0, 8, 8, 0, 32, 32, 0, 16, 16, 16
};
int SwapCount = 0;  /* Swap count */
int SwapLimit = 0;  /* Swap limit */
int SwapTable[16] = {  /* Swap table */
    0,5121,5165,5117,4374,4453,4370,4680,4742,4676,5278,5359,5274,4931,4939,
        4908};
int SwapResult = 0;  /* Swap result */
int SwapStatus = 0;  /* Swap status */
typedef struct {
    unsigned available;  /* Available */
    struct {
        unsigned save, restore, release;  /* Save, Restore, Release */
    } call[12];
} SwapVectors;

SwapVectors SwapCalls = {  /* Swap calls */
    0, {
        {4184, 4227, 4158}, {4358, 4364, 4354}, {4358, 4364, 4354},
        {4358, 4364, 4354}, {5065, 5091, 5061}, {4660, 4668, 4656},
        {4660, 4668, 4656}, {4660, 4668, 4656}, {4660, 4668, 4656},
        {4660, 4668, 4656}, {4660, 4668, 4656}, {5214, 5244, 5210}
    }
};
