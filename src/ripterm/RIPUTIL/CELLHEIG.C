/* Cell height. */

extern char FontHeights[];  /* Font heights shared across routines */
extern char FontNumber;  /* Font number shared across routines */

/* Determine the cell height. */
int far CellHeight(void)
{
    return (*(signed char *)&FontHeights[FontNumber << 1]);
}
