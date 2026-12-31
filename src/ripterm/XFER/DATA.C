/* File transfer buffers and callbacks. */

extern char XferLabel1[21];
char far *XferLabel1Ptr = (char far *)&XferLabel1;
char XferTxtFailedAllocateXfer[34] = "Failed to allocate XFER buffer(s)";
char XferLabel1[21] =
    "\030\030\030\030\030\030\030\030\030\030\b\b\b\b\b\b\b\b\b\b";
char XferFmtOpeningFileS[16] = "Opening file %s";
char XferTxtRb[3] = "rb";
char XferTxtAb[3] = "ab";
char XferTxtWb[3] = "wb";
char XferFmtResumingAtOffsetLd[23] = "Resuming at offset %ld";
char XferTxtFailedOpenFile[20] = "Failed to open file";
char XferTxtTransferAborted[21] = "Transfer aborted...";
