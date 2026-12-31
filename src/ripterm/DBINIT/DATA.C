/* Database startup. */

extern char DbinitTxtPhysicalIndex[15];  /* Display text for physical index */
unsigned char DbinitFlag = 0;  /* Dbinit flag */
char DbIndexRecordsBuf[4] = {0};  /* Referenced by DbIndexRecords */
char far *DbinitPhysicalIndexPtr = (char far *)&DbinitTxtPhysicalIndex;  /* Used by DbIndexHeader and DbIndexRecords */
int DbError = 0;                            /* last database error */
char DbinitTxtPhysicalIndex[15] = "Physical Index";  /* Display text for physical index */
