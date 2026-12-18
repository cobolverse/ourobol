       IDENTIFICATION DIVISION.
       PROGRAM-ID. CONDS.
      * relation, class and sign conditions; alphanumeric compare
      * pads with spaces
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       01 A                        PIC X(5) VALUE "ABC".
       01 B                        PIC X(3) VALUE "ABC".
       01 N                        PIC S9(3) VALUE -5.
       01 U                        PIC 9(3) VALUE 42.
       01 T                        PIC X(4) VALUE "12a4".
       PROCEDURE DIVISION.
       MAIN-PARA.
           IF A = B DISPLAY "A = B" END-IF
           IF A = "ABC  " DISPLAY "A = ABC  " END-IF
           IF A > "ABB" DISPLAY "A > ABB" END-IF
           IF A NOT < "ABD" DISPLAY "wrong" ELSE DISPLAY "A < ABD"
           END-IF
           IF A = SPACES DISPLAY "wrong" ELSE DISPLAY "A not spaces"
           END-IF
           IF A(4:2) = SPACES DISPLAY "tail spaces" END-IF
           IF N < 0 AND N IS NEGATIVE DISPLAY "N negative" END-IF
           IF N + 10 IS POSITIVE DISPLAY "N + 10 positive" END-IF
           IF U IS NUMERIC DISPLAY "U numeric" END-IF
           IF T IS NOT NUMERIC DISPLAY "T not numeric" END-IF
           IF T(1:2) IS NUMERIC DISPLAY "T(1:2) numeric" END-IF
           IF A IS ALPHABETIC DISPLAY "A alphabetic" END-IF
           IF U GREATER THAN 41 AND U LESS THAN OR EQUAL TO 42
               DISPLAY "41 < U <= 42"
           END-IF
           IF U = "042" DISPLAY "U = '042'" END-IF
           IF U * 2 = 84 AND (U - 2) / 4 = 10
               DISPLAY "arithmetic in conditions"
           END-IF
           IF NOT (U = 1 OR U = 2) DISPLAY "not 1 or 2" END-IF
           IF U EQUAL 42 DISPLAY "EQUAL 42" END-IF
           IF ZERO < U DISPLAY "ZERO < U" END-IF
           IF U >= 42 AND U <= 42 AND U NOT = 43
               DISPLAY "U is 42"
           END-IF
           STOP RUN.
