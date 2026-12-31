/* Param table. */

extern char ParamTableData[];
extern char ParamTableData2[];
extern char ParamTableData3[];
extern char ParamTableData4[];
extern char ParamTableData5[];
extern char ParamTableData6[];
extern char ParamTableData7[];
extern char ParamTableData8[];
extern char ParamTableData9[];
extern char ParamTableData10[];
extern char ParamTableData11[];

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
