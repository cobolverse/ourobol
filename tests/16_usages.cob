       IDENTIFICATION DIVISION.
       PROGRAM-ID. USAGES.
      * PACKED-DECIMAL, BINARY, COMP-5 and BINARY-CHAR and the like:
      * VALUE, DISPLAY, MOVE, arithmetic, truncation and wraparound
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       01 P1A PIC S9(5) PACKED-DECIMAL VALUE -123.
       01 P2A PIC 9(4) COMP-3 VALUE 42.
       01 P3A PIC S9(3)V99 COMP-3 VALUE 12.5.
       01 B1A PIC S9(4) COMP VALUE -2.
       01 B2A PIC 9(2) BINARY VALUE 7.
       01 B3A PIC S9(9) COMP-4 VALUE 100000.
       01 B4A PIC S9(18) BINARY VALUE -1.
       01 C1A PIC S9(4) COMP-5 VALUE 300.
       01 C2A PIC 9(4) COMP-5 VALUE 9999.
       01 BCA USAGE BINARY-CHAR VALUE -5.
       01 BCUA BINARY-CHAR UNSIGNED VALUE 200.
       01 BSA BINARY-SHORT VALUE 1000.
       01 BLA BINARY-LONG VALUE -70000.
       01 BDA BINARY-DOUBLE UNSIGNED VALUE 5.
       01 BVA PIC S9(3)V9 COMP VALUE -1.5.
       01 D1B BINARY-DOUBLE VALUE -5.
       01 D2B PIC S9(18) COMP-5 VALUE 7.
       01 D3B PIC S9(3)V9 COMP-5 VALUE 1.5.
       01 D4B PIC 9(2) COMP-5 VALUE 3.
       01 D5B PIC S9(4) COMP-5 VALUE 32767.
       01 D6B BINARY-LONG UNSIGNED VALUE 1.
       01 D7B BINARY-SHORT SIGNED VALUE -1.
       01 D8B PIC 9(5) COMP-5 VALUE 1.
       01 XB PIC X(10).
       01 NB PIC S9(5).
       01 B1C PIC 9(2) COMP VALUE 3.
       01 B2C PIC 9(4) COMP VALUE 3.
       01 P1C PIC 9(3) COMP-3 VALUE 3.
       01 P2C PIC S9(5) COMP-3 VALUE -123.
       01 BCC BINARY-CHAR VALUE -5.
       01 BLC BINARY-LONG VALUE -5.
       01 BDC BINARY-DOUBLE VALUE 5.
       01 C5C PIC S9(3) COMP-5 VALUE -7.
       01 C6C PIC 9(3) COMP-5 VALUE 3.
       01 XC PIC X(22).
       PROCEDURE DIVISION.
           DISPLAY P1A " " P2A " " P3A
           DISPLAY B1A " " B2A " " B3A " " B4A
           DISPLAY C1A " " C2A
           DISPLAY BCA " " BCUA " " BSA " " BLA " " BDA " " BVA
           ADD 99999 TO B1A
           DISPLAY B1A
           ADD 99999 TO C2A
           DISPLAY C2A
           MOVE 70000 TO C1A
           DISPLAY C1A
           ADD 1000 TO BCUA
           DISPLAY BCUA
           ADD 200 TO BCA
           DISPLAY BCA
           MOVE 123456 TO P2A
           DISPLAY P2A
           COMPUTE P3A = P3A * -3
           DISPLAY P3A
           MOVE P3A TO B1A
           DISPLAY B1A
           MOVE B1A TO P1A
           DISPLAY P1A
           IF P1A = -37 DISPLAY "EQ" END-IF
           MOVE P1A TO BLA
           DISPLAY BLA
           MOVE BLA TO C2A
           DISPLAY C2A
           DISPLAY D1B " " D2B " " D3B " " D4B " " D5B
           DISPLAY D6B " " D7B " " D8B
           ADD 1 TO D5B
           DISPLAY D5B
           SUBTRACT 4 FROM D4B
           DISPLAY D4B
           MOVE -3 TO D6B
           DISPLAY D6B
           MOVE D7B TO XB
           DISPLAY "[" XB "]"
           MOVE D3B TO NB
           DISPLAY NB
           MOVE "12" TO D8B
           DISPLAY D8B
           COMPUTE D3B = 3276.8
           DISPLAY D3B
           IF D7B < 0 DISPLAY "NEG" END-IF
           IF D4B NUMERIC DISPLAY "NUM" END-IF
           SUBTRACT 4 FROM B1C
           DISPLAY B1C
           MOVE -4 TO B2C
           DISPLAY B2C
           SUBTRACT 4 FROM P1C
           DISPLAY P1C
           MOVE -4 TO P1C
           DISPLAY P1C
           SUBTRACT 4 FROM C6C
           DISPLAY C6C
           MOVE -4 TO C6C
           DISPLAY C6C
           MOVE P2C TO XC
           DISPLAY "[" XC "]"
           MOVE B2C TO XC
           DISPLAY "[" XC "]"
           MOVE BCC TO XC
           DISPLAY "[" XC "]"
           MOVE BLC TO XC
           DISPLAY "[" XC "]"
           MOVE BDC TO XC
           DISPLAY "[" XC "]"
           MOVE C5C TO XC
           DISPLAY "[" XC "]"
           MOVE 12345 TO B2C
           DISPLAY B2C
           COMPUTE B2C = 99999 + 1
           DISPLAY B2C
           MOVE 300 TO BCC
           DISPLAY BCC
           MOVE "  -12" TO C5C
           DISPLAY C5C
           MOVE 1000 TO C5C
           DISPLAY C5C
           MOVE 40000 TO C5C
           DISPLAY C5C
           IF P2C NUMERIC DISPLAY "NUM" END-IF
           IF BCC = -5 DISPLAY "EQ" END-IF
           STOP RUN.
