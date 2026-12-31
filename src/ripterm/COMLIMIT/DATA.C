/* Port count. */

typedef struct {
    int ports;
    char copyright[90];
    char parity[6];
} SerialInfo;

SerialInfo PortCount = {
    0,
    "Copyright (C) 1985, 1986, 1987, 1988, 1989 Greenleaf Software Inc.\n"
    "  All Rights Reserved.",
    "NOESM"
};
