/* Free button image. */

extern long ButtonImage;  /* Referenced by FreeButtonImage */
extern int far farfree();

/* Free button image. Calls farfree. */
void far FreeButtonImage(void)
{
    if (ButtonImage) {
        farfree(ButtonImage);
        ButtonImage = 0L;
    }
}
