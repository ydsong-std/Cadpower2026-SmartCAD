#ifndef ZIPERRORSTRINGS
#define ZIPERRORSTRINGS
// Error message equivalences for DZIP32.DLL
char *ZIPerrors[22] = {
/*  0 */  "",
/*  1 */  "Busy, can't enter now",
/*  2 */  "Unexpected end of zip file",
/*  3 */  "Zip file structure invalid",
/*  4 */  "Out of memory",
/*  5 */  "Internal logic error",
/*  6 */  "Entry too big to split",
/*  7 */  "Invalid comment format",
/*  8 */  "Zip file invalid or insufficient memory",
/*  9 */  "Application cancelled operation",
/* 10 */  "Temporary file failure",
/* 11 */  "Input file read failure",
/* 12 */  "Nothing to do!",
/* 13 */  "Missing or empty zip file",
/* 14 */  "Output file write failure, possible disk full",
/* 15 */  "Could not create output file",
/* 16 */  "Invalid combination of control parameters",
/* 17 */  "Could not complete operation",
/* 18 */  "File not found or no read permission",
/* 19 */  "Media Error Encountered",
/* 20 */  "Invalid combination of Multi-Volume control parameters",
/* 21 */  "Improper use of Multi-Volume Zip file",
};
#else
extern char *ZIPerrors[22];
#endif
