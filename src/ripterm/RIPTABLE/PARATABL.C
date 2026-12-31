/* Param table. */

extern char ParamTableData[];  /* Referenced by ParamTable */
extern char ParamTableData2[];  /* Referenced by ParamTable */
extern char ParamTableData3[];  /* Referenced by ParamTable */
extern char ParamTableData4[];  /* Referenced by ParamTable */
extern char ParamTableData5[];  /* Referenced by ParamTable */
extern char ParamTableData6[];  /* Referenced by ParamTable */
extern char ParamTableData7[];  /* Referenced by ParamTable */
extern char ParamTableData8[];  /* Referenced by ParamTable */
extern char ParamTableData9[];  /* Referenced by ParamTable */
extern char ParamTableData10[];  /* Referenced by ParamTable */
extern char ParamTableData11[];  /* Referenced by ParamTable */

/* Determine the parameter table. Called by ParamSize. */
long far ParamTable(int value, int count)
{
    switch (value) {
    case 0:
        return &ParamTableData[count << 2];
    case 1:
        return &ParamTableData2[count << 2];
    case 2:
        return &ParamTableData3[count << 2];
    case 3:
        return &ParamTableData4[count << 2];
    case 4:
        return &ParamTableData5[count << 2];
    case 5:
        return &ParamTableData6[count << 2];
    case 6:
        return &ParamTableData7[count << 2];
    case 7:
        return &ParamTableData8[count << 2];
    case 8:
        return &ParamTableData9[count << 2];
    case 9:
        return &ParamTableData10[count << 2];
    case 10:
        return &ParamTableData11[count << 2];
    }
    return 0L;
}
