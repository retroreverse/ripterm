/* Text field editing. */

int EditHeight;  /* Used by Choose and BlankCell */
int EditWidth;  /* Used by Choose and BlankCell */
int InsertMode = 0;  /* Used by EditKey and EditLine */
int EditLineValue = 0;  /* Referenced by EditLine */
int EditlineValue2 = 0;  /* Shared by EditKey and EditLine */
int EditCode = 0;  /* Shared by EditKey and EditLine */
int EditImage = 1;  /* Used by EditCaret and EditChar */
int EditLineValue3 = 0;  /* Referenced by EditLine */
char EditlineTxtW[2] = "W";  /* Display text for EditMetrics */
char EditlineFmtS[4] = "%s ";  /* Format template for EditLine */
char EditlineTxtTextTooWideFit[21] = "Text too wide to fit";  /* Display text for EditLine */
char EditlineFmtS2[3] = "%s";  /* Format template for EditChar */
char EditlineFmtC[4] = "%c";  /* Format template for EditChar */
