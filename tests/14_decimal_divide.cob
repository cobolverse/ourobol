       IDENTIFICATION DIVISION.
       PROGRAM-ID. DECDIV.
      * division: quotients inside expressions, DIVIDE, REMAINDER
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       01 A                        PIC 9(3)V99.
       01 C                        PIC S9(3)V99.
       01 D                        PIC 9V9(4).
       01 E                        PIC 9(4).
       01 I                        PIC S99V9.
       01 N                        PIC 9(4).
       01 Q                        PIC 99 VALUE 7.
       01 R                        PIC 99.
       PROCEDURE DIVISION.
           COMPUTE D = 1 / 3
           DISPLAY D
           COMPUTE D ROUNDED = 2 / 3
           DISPLAY D
           COMPUTE E = (1 / 3) * 3
           DISPLAY E
           COMPUTE D = (1 / 3) * 3
           DISPLAY D
           COMPUTE A = 10 / 4 + 7 / 2
           DISPLAY A
           COMPUTE E = 7 / 2 * 2
           DISPLAY E
           COMPUTE E ROUNDED = 7 / 2
           DISPLAY E
           COMPUTE Q = Q / 2 * 2
           DISPLAY Q
           COMPUTE A = 1000 / 3
           DISPLAY A
           COMPUTE N = 123456 / 7 / 3
           DISPLAY N
           COMPUTE A = 5 / 3 * 3 + 0.004
           DISPLAY A
           COMPUTE A ROUNDED = 5 / 3 * 3
           DISPLAY A
           COMPUTE A = 1 / 7 * 7
           DISPLAY A
           COMPUTE A = 1 - 1 / 3 - 1 / 3 - 1 / 3
           DISPLAY A
           COMPUTE I = - 1 / 3
           DISPLAY I
           COMPUTE I = (- 1) / 3 * 3
           DISPLAY I
           DIVIDE 7 BY 2.5 GIVING A REMAINDER C
           DISPLAY A " " C
           DIVIDE 7 BY 3 GIVING A ROUNDED REMAINDER C
           DISPLAY A " " C
           DIVIDE 3 INTO 10 GIVING A REMAINDER C
           DISPLAY A " " C
           DIVIDE 17 BY 5 GIVING R REMAINDER Q
           DISPLAY R " " Q
           MOVE 10 TO A
           DIVIDE 4 INTO A
           DISPLAY A
           DIVIDE 0.3 INTO A ROUNDED
           DISPLAY A
           STOP RUN.
