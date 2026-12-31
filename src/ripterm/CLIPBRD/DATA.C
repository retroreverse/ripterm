/* Icon output and image clipboard. */

unsigned char WriteIconFlag = 0;  /* Referenced by WriteIcon */
char ClipbrdTxtIcn[5] = ".ICN";  /* Display text for WriteIcon */
char ClipbrdFmtCannotCreateFileS[22] = "Cannot create file %s";  /* Format template for WriteIcon */
char ClipbrdTxtErrorWritingFile[22] = "Error writing to file";  /* Display text for WriteIcon */
char ClipbrdTxtImageTooLarge[16] = "Image too large";  /* Display text for CopyImage */
