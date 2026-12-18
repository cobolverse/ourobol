       IDENTIFICATION DIVISION.
       PROGRAM-ID. ARITH.
      * ADD, SUBTRACT, MULTIPLY, DIVIDE, COMPUTE; truncation on store
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       01 A                        PIC 9(4) VALUE 1234.
       01 B                        PIC S9(4) VALUE -17.
       01 C                        PIC 99.
       01 D                        PIC S9(9).
       01 Q                        PIC S9(4).
       01 R                        PIC S9(4).
       PROCEDURE DIVISION.
       MAIN-PARA.
           ADD 1 TO A
           DISPLAY A
           ADD A B GIVING D
           DISPLAY D
           SUBTRACT 5 FROM B
           DISPLAY B
           SUBTRACT 1 2 FROM A GIVING D
           DISPLAY D
           MULTIPLY 3 BY B
           DISPLAY B
           MULTIPLY A BY 2 GIVING D
           DISPLAY D
           MOVE 12345 TO C
           DISPLAY C
           COMPUTE C = A * 3
           DISPLAY C
           COMPUTE D = (A + 2) * -3 - B ** 2
           DISPLAY D
           COMPUTE D = - A + 2
           DISPLAY D
           DIVIDE 7 INTO A
           DISPLAY A
           DIVIDE -7 INTO B
           DISPLAY B
           DIVIDE 100 BY 7 GIVING Q REMAINDER R
           DISPLAY Q " " R
           DIVIDE -100 BY 7 GIVING Q REMAINDER R
           DISPLAY Q " " R
           COMPUTE D = 2 ** 10
           DISPLAY D
           COMPUTE A = -55
           DISPLAY A
           STOP RUN.
