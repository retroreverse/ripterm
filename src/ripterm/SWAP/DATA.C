/* Program swap and DOS execution. */

unsigned char SwapFlags = 0;
int SwapHandle = 0;
char SwapPath[66] = {0};                    /* temporary swap file */
typedef struct {
    char drive;
    char path[65];
    char work[1040];
} SwapArea;

SwapArea SwapBuffer = { 0, "\\" };
unsigned char SwapState = 0;
unsigned char SwapMode = 0;
typedef struct {
    char active;
    char emm[9], shell[9];
    char work[6];
} SwapSettings;

SwapSettings SwapInfo = { 0, "EMMXXXX0", "COMSPEC=" };
int SwapSize = 0;
int SwapType = 0;
unsigned char SwapMethod = 0;
char SwapOrder[13] = {                      /* swap method masks */
    0, 1, 4, 0, 8, 8, 0, 32, 32, 0, 16, 16, 16
};
int SwapCount = 0;
int SwapLimit = 0;
int SwapTable[16] = {
    0,5121,5165,5117,4374,4453,4370,4680,4742,4676,5278,5359,5274,4931,4939,
        4908};
int SwapResult = 0;
int SwapStatus = 0;
typedef struct {
    unsigned available;
    struct {
        unsigned save, restore, release;
    } call[12];
} SwapVectors;

SwapVectors SwapCalls = {
    0, {
        {4184, 4227, 4158}, {4358, 4364, 4354}, {4358, 4364, 4354},
        {4358, 4364, 4354}, {5065, 5091, 5061}, {4660, 4668, 4656},
        {4660, 4668, 4656}, {4660, 4668, 4656}, {4660, 4668, 4656},
        {4660, 4668, 4656}, {4660, 4668, 4656}, {5214, 5244, 5210}
    }
};
