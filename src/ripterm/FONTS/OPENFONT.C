/* Open fonts. */

extern long FontData;  /* Font data shared across routines */
extern int FontHandle;  /* Font handle shared across routines */
extern int FontCount;  /* Shared by FindFont and OpenFonts */
extern char FontsFmtCantSFontFileS[];  /* Format template for OpenFonts */
extern char FontsTxtOpen[];  /* Display text for OpenFonts */
extern char FontsTxtRead[];  /* Display text for OpenFonts */
extern char OpenFontsData[];  /* Referenced by OpenFonts */
extern char _streams[];  /* Streams shared across routines */
extern int far close();
extern int far farfree();
extern int far fprintf();
extern long far malloc();
extern int far open();
extern int far strcmp();
extern int far read();

/* Open fonts. Uses open and farfree. */
long far OpenFonts(long data)
{
    int value;  /* Result from open */
    long result;  /* Result from malloc */
    int temp;
    char buf[24];  /* Passed to strcmp */

    FontData = 0L;
    FontCount = 0;
    if ((value = open(data, -32767)) == (-1)) {
        fprintf((_streams + 40), FontsFmtCantSFontFileS, FontsTxtOpen, data);
        return 0L;
    }
    if ((read(value, buf, 26)) != 26 || strcmp(buf, OpenFontsData)) {
        close(value);
        fprintf((_streams + 40), FontsFmtCantSFontFileS, FontsTxtRead, data);
        return 0L;
    }
    FontCount = temp;
    if (FontCount <= 0 || FontCount > 255) {
        close(value);
        fprintf((_streams + 40), FontsFmtCantSFontFileS, FontsTxtRead, data);
    } else {
        if (!(result = malloc(FontCount * 42))) {
            fprintf((_streams + 40), FontsFmtCantSFontFileS, FontsTxtRead,
                data);
            close(value);
        } else {
            if ((read(value, result, FontCount * 42)) == (FontCount * 42)) {
                goto resume;
            }
            fprintf((_streams + 40), FontsFmtCantSFontFileS, FontsTxtRead,
                data);
            close(value);
            farfree(result);
        }
    }
    FontCount = 0;
    return 0L;
resume:;
    FontData = result;
    FontHandle = value;
    return result;
}
