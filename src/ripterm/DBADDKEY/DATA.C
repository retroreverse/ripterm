/* Record index updates. */

unsigned char PositionTag = 254;  /* Used by DbCompare and DbGetBlock */
int DbList = 0;  /* Used by DbBuffer and DbCloseFile */
int DbDoneValue = 0;  /* Referenced by DbDone */
int DbKeyBuf = 0;  /* Used by DbAddKey and DbDeleteKey */
int DbDoneValue2 = 0;  /* Referenced by DbDone */
int DbKeyLimit = 0;  /* Used by DbAddKey and DbDeleteKey */
unsigned char DbKeyLen = 0;  /* Used by DbAddKey and DbDeleteKey */
