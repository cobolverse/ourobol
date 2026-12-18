       IDENTIFICATION DIVISION.
       PROGRAM-ID. CONTROL1.
      * IF/ELSE nesting, EVALUATE, PERFORM forms, GO TO, EXIT
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       01 N                        PIC 99.
       01 K                        PIC 999 VALUE 0.
       01 CHR                       PIC X.
       01 FLAG                     PIC X VALUE "N".
           88 FLAG-ON              VALUE "Y".
           88 FLAG-ANY             VALUES "Y" "M".
       PROCEDURE DIVISION.
       MAIN-PARA.
           PERFORM VARYING N FROM 1 BY 1 UNTIL N > 12
               EVALUATE TRUE
                   WHEN N = 1
                   WHEN N = 2
                       DISPLAY N " small"
                   WHEN N < 6 AND NOT N = 4
                       DISPLAY N " medium"
                   WHEN N = 4 OR (N > 9 AND N < 11)
                       DISPLAY N " special"
                   WHEN OTHER
                       IF N > 10
                           DISPLAY N " big"
                       ELSE
                           IF N = 7
                               DISPLAY N " seven"
                           ELSE
                               DISPLAY N " other"
                           END-IF
                       END-IF
               END-EVALUATE
           END-PERFORM
           MOVE "b" TO CHR
           EVALUATE CHR
               WHEN "a"
                   DISPLAY "is a"
               WHEN "b" THRU "d"
                   DISPLAY "b to d"
               WHEN OTHER
                   DISPLAY "other"
           END-EVALUATE
           PERFORM COUNT-UP 3 TIMES
           DISPLAY "K=" K
           PERFORM COUNT-UP UNTIL K >= 7
           DISPLAY "K=" K
           PERFORM STEP-A THRU STEP-B
           DISPLAY "K=" K
           PERFORM WITH TEST AFTER UNTIL K > 100
               ADD 50 TO K
           END-PERFORM
           DISPLAY "K=" K
           PERFORM 2 TIMES
               DISPLAY "twice"
           END-PERFORM
           IF FLAG-ON
               DISPLAY "flag on"
           ELSE
               DISPLAY "flag off"
           END-IF
           SET FLAG-ON TO TRUE
           IF FLAG-ON AND FLAG-ANY
               DISPLAY "flag on now " FLAG
           END-IF
           MOVE "M" TO FLAG
           IF NOT FLAG-ON AND FLAG-ANY
               DISPLAY "flag maybe"
           END-IF
           PERFORM SKIPPER
           GO TO FINISH.
       COUNT-UP.
           ADD 1 TO K.
       STEP-A.
           ADD 10 TO K.
       STEP-B.
           ADD 20 TO K.
       SKIPPER.
           DISPLAY "before exit"
           IF K > 0
               EXIT PARAGRAPH
           END-IF
           DISPLAY "not reached".
       FINISH.
           DISPLAY "done"
           STOP RUN.
