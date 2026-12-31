/* Dialog boxes, pull-down menus and terminal settings. */

#ifndef RIPTYPES_H
#define RIPTYPES_H

#pragma option -a-

/* A negative position counts from the right or bottom of the window. */
typedef struct {
    int x, y;
    int flags;                          /* label placement */
} ButtonPos;

typedef struct {
    ButtonPos pos;
    void far *normal, *pressed;         /* BGI pictures */
    int face, size;                     /* -1 for plain lettering */
} ButtonHead;

typedef struct {
    ButtonHead head;
    char far *label;
    int limit;                          /* length of edit field */
} FieldHead;

typedef struct {
    unsigned char down, latch;          /* stay down after release */
    signed char color;                  /* -1 for no frame */
    unsigned char active;
    void (far *action)();
    unsigned char scan;                 /* BIOS scan code */
} ButtonKey;

typedef struct {
    int enter, edit;                    /* default button, text entry */
    int help;
    char spare[5];
    int height, width;                  /* set by ShowButton */
    int (far *check)();                 /* edit routine */
} ButtonEdit;

typedef struct {
    ButtonKey key;
    ButtonEdit edit;
} ButtonStateRec;

typedef struct {
    int limit;
    char far *text;
    ButtonStateRec state;
} ButtonStyle;

/* Each slot runs from the position through the edit routine. */
typedef struct {
    FieldHead field;
    char far *text;
    ButtonStateRec state;
} DialogButton;

typedef char CheckButtonSize[sizeof(DialogButton) == 56 ? 1 : -1];

/* Labels, edit buffers and pictures have separate names in the tables. */
typedef struct { ButtonStyle style; ButtonHead next; } LabelButton;
typedef struct { ButtonStyle style; FieldHead next; } LabelField;
typedef struct { ButtonStyle style; ButtonPos next; } LabelIcon;
typedef struct { ButtonStateRec state; ButtonHead next; } StateButton;
typedef struct { ButtonStateRec state; FieldHead next; } StateField;
typedef struct { ButtonStateRec state; ButtonPos next; } StateIcon;
typedef struct {
    char far *label;
    ButtonStyle style;
    ButtonHead next;
} ListRow;

typedef struct {
    int face, size;
    char far *label;
    ButtonStyle style;
} IconStyle;

typedef struct { IconStyle icon; ButtonPos next; } IconPair;
typedef struct { void far *pressed; IconPair pair; } ScrollIcon;
typedef struct {
    void far *pressed;
    IconStyle icon;
    ButtonHead next;
} ScrollButton;

#define BUTTON(x,y,f)   { {x,y,f}, 0, 0, 0, 1 }
#define PROMPT(x,y)     { {x,y,0}, 0, 0, -1, 2 }
#define FIELD(x,y,n)    { { {x,y,0}, 0, 0, -1, 0 }, 0, n }
#define PUSH(k,d)       { {0,0,-1,1,0,k}, {d,0,-1} }
#define ROW_KEY(k)      { {0,1,-1,1,0,k}, {0,0,-1} }
#define TOGGLE          ROW_KEY(0)
#define ENTRY(e,h)      { {0,1,-1,1,0,0}, {0,e,h} }
#define LABEL(k,d)      { 0, 0, PUSH(k,d) }
#define TEXT_ONLY       { 0, 0, { {0,0,0,0,0,0}, {0,0,-1} } }
#define PICTURE(k)      { -1, 0, 0, LABEL(k,0) }

typedef struct {
    int disabled, highlight, checked;
    int help;
} MenuItemFlags;

typedef struct {
    char far *text;
    MenuItemFlags choice;
} MenuItem;

typedef struct {
    MenuItemFlags choice;
    MenuItem rule;
} MenuGroup;

typedef struct {
    MenuItemFlags choice;
    MenuItem extra[5];
} TransferMenu;

#define GROUP(h) { {0, 0, 0, h}, {0, {1, 1, 0, 0}} }

typedef struct {
    int left, top, right, bottom;
} MenuRect;

typedef struct {
    int checkColumn;                    /* allow room for check marks */
    MenuRect title;
    int selection, open;
    MenuRect drop;
    unsigned imageSize;
} MenuLayout;

typedef struct {
    unsigned char width, height;
} CellSize;

typedef struct {
    unsigned char height;               /* first width precedes the table */
    CellSize other[4];
} ScreenSizes;

typedef struct {
    int statusLine;
    char dialMode;                      /* tone or pulse */
} ModemDefaults;

#pragma option -a.
#endif
