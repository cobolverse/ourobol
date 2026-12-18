       IDENTIFICATION DIVISION.
       PROGRAM-ID. DECIMALS.
      * decimal items: VALUE, DISPLAY, MOVE, arithmetic, ROUNDED
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       01 A                        PIC 9(3)V99 VALUE 1.5.
       01 B                        PIC S9(3)V99 VALUE -12.34.
       01 C                        PIC S9(3)V99 VALUE 7.
       01 D                        PIC 9V9(4).
       01 E                        PIC 9(4).
       01 F                        PIC S9(4).
       01 I                        PIC S99V9.
       01 K                        PIC V99.
       01 X                        PIC X(6).
       01 GRP.
           05 GA                   PIC X(5).
       PROCEDURE DIVISION.
           DISPLAY A " " B " " C
           DISPLAY 1.5 " " -0.25 " " 12 " " +1.5 " " 01.50 " " 007
           MOVE "123" TO A
           DISPLAY A
           MOVE 12.345 TO A
           DISPLAY A
           MOVE B TO E
           DISPLAY E
           MOVE B TO F
           DISPLAY F
           MOVE -5 TO A
           DISPLAY A
           MOVE -0.01 TO I
           DISPLAY I
           MOVE 0.25 TO K
           DISPLAY K
           MOVE A TO GRP
           DISPLAY "[" GRP "]"
      * alphanumeric to decimal
           MOVE "1.5" TO A
           DISPLAY A
           MOVE "12.345" TO A
           DISPLAY A
           MOVE "12345" TO A
           DISPLAY A
           MOVE "7" TO K
           DISPLAY K
           MOVE "  12  " TO X
           MOVE X TO A
           DISPLAY A
      * arithmetic
           COMPUTE I ROUNDED = -2.25
           DISPLAY I
           COMPUTE I ROUNDED = -2.24
           DISPLAY I
           COMPUTE I = -2.29
           DISPLAY I
           COMPUTE I = -0.01
           DISPLAY I
           MOVE 2.33 TO A
           ADD 0.005 TO A
           DISPLAY A
           ADD 0.005 TO A ROUNDED
           DISPLAY A
           MULTIPLY 1.5 BY A
           DISPLAY A
           COMPUTE A = 1.5 ** 2
           DISPLAY A
           COMPUTE A = 2 ** -1
           DISPLAY A
           SUBTRACT 0.01 FROM A GIVING B
           DISPLAY B
           SUBTRACT 1.25 0.5 FROM B
           DISPLAY B
           MULTIPLY B BY 2 GIVING C
           DISPLAY C
           COMPUTE E = 2.5 * 3
           DISPLAY E
           COMPUTE A = 999.99 + 1
           DISPLAY A
           MOVE 9.99 TO K
           DISPLAY K
           COMPUTE E = 010 + 0.5
           DISPLAY E
           MOVE 010.50 TO A
           DISPLAY A
           STOP RUN.
