/* Serial port descriptors. */

char PortTable[490] = {0};  /* Referenced by PortInfo */
int ComtableTable[12] = {  /* Comtable table */
    1016,760,1000,744,1016,760,12832,12840,16928,16936,21024,21032};
char ComtableData[12] = {                   /* interrupt vectors */
    12, 11, 12, 11, 12, 11, 11, 11, 11, 11, 11, 11
};
char ComtableData2[12] = {                  /* IRQ lines */
    4, 3, 4, 3, 4, 3, 3, 3, 3, 3, 3, 3
};
char ComtableBuf[288] = {0};  /* Comtable buffer */
