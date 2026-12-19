       IDENTIFICATION DIVISION.
       PROGRAM-ID. DECCTL.
      * decimals in conditions, EVALUATE, 88 levels and PERFORM VARYING
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       01 A                        PIC 9(3)V99 VALUE 1.5.
       01 B                        PIC S9(3)V99 VALUE -12.34.
       01 J                        PIC S9(3)V99 VALUE -0.5.
           88 J-HALF               VALUE -0.5.
           88 J-RANGE              VALUE 1.25 2 2.75.
       01 K                        PIC 9V99.
       01 N                        PIC 9(4) VALUE 6.
       PROCEDURE DIVISION.
           IF 1.50 = 1.5 DISPLAY "EQ" END-IF
           IF B < -12.3 DISPLAY "LT" END-IF
           IF A > 1 DISPLAY "GT1" END-IF
           IF A NOT = 1.5 DISPLAY "BAD" ELSE DISPLAY "A=1.5" END-IF
           IF A < N DISPLAY "A<N" END-IF
           IF B NEGATIVE DISPLAY "NEG" END-IF
           IF A * 4 = N DISPLAY "A*4=N" END-IF
           IF N / 4 = A DISPLAY "N/4=A" END-IF
           IF J-HALF DISPLAY "HALF" END-IF
           MOVE 2 TO J
           IF J-RANGE DISPLAY "RANGE" END-IF
           MOVE 2.5 TO J
           IF NOT J-RANGE DISPLAY "OUT" END-IF
           PERFORM VARYING K FROM 0.5 BY 0.25 UNTIL K > 1.2
               DISPLAY K
           END-PERFORM
           EVALUATE A
               WHEN 1.5 DISPLAY "W1"
               WHEN OTHER DISPLAY "WO"
           END-EVALUATE
           EVALUATE TRUE
               WHEN A > 1.49 AND A < 1.51 DISPLAY "W2"
           END-EVALUATE
           STOP RUN.
