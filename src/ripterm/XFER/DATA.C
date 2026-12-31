/* File transfer buffers and callbacks. */

extern char XferLabel1[21];  /* Transfer label 1 */
char far *XferLabel1Ptr = (char far *)&XferLabel1;  /* Referenced by EndXfer */
char XferTxtFailedAllocateXfer[34] = "Failed to allocate XFER buffer(s)";  /* Display text for StartXfer */
char XferLabel1[21] =  /* Transfer label 1 */
    "\030\030\030\030\030\030\030\030\030\030\b\b\b\b\b\b\b\b\b\b";
char XferFmtOpeningFileS[16] = "Opening file %s";  /* Format template for OpenXferFile */
char XferTxtRb[3] = "rb";  /* Display text for OpenXferFile */
char XferTxtAb[3] = "ab";  /* Display text for OpenXferFile */
char XferTxtWb[3] = "wb";  /* Display text for OpenXferFile */
char XferFmtResumingAtOffsetLd[23] = "Resuming at offset %ld";  /* Format template for OpenXferFile */
char XferTxtFailedOpenFile[20] = "Failed to open file";  /* Display text for OpenXferFile */
char XferTxtTransferAborted[21] = "Transfer aborted...";  /* Display text for AbortXfer */
