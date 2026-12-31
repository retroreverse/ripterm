/* Database startup. */

extern char DbinitTxtPhysicalIndex[15];
unsigned char DbinitFlag = 0;
char DbIndexRecordsBuf[4] = {0};
char far *DbinitPhysicalIndexPtr = (char far *)&DbinitTxtPhysicalIndex;
int DbError = 0;                            /* last database error */
char DbinitTxtPhysicalIndex[15] = "Physical Index";
