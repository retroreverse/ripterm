/* Open fonts. */

extern long FontData;
extern int FontHandle;
extern int FontCount;
extern char FontsFmtCantSFontFileS[];
extern char FontsTxtOpen[];
extern char FontsTxtRead[];
extern char OpenFontsData[];
extern char _streams[];
extern int far close();
extern int far farfree();
extern int far fprintf();
extern long far malloc();
extern int far open();
extern int far strcmp();
extern int far read();

long far OpenFonts(long data)
{
    int value;
    long result;
    int temp;
    char buf[24];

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
