      *> Numbers nobody looks at the digits of are kept as C integers.
      *> Everything here looks at some, one way each, next to others that
      *> stay integers. The output must not show which is which.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. KEPTNUM.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       01  A-CUT         PIC S99.
       01  B-CUT         PIC S99V9 COMP-3.
       01  C-CUT         PIC S9(4) BINARY.
       01  D-BIG         PIC S9(18).
       01  E-BIG         PIC S9(11)V9(7) COMP-3.
       01  F-UNS         PIC 9(3).
       01  G-COUNT       PIC 9(5) VALUE 0.
       01  H-WIDE        PIC S9(9) VALUE -100.
      *> Seen through a REDEFINES.
       01  R-NUM         PIC 9(6) VALUE 123456.
       01  R-TXT REDEFINES R-NUM PIC X(6).
      *> Seen through the group.
       01  G-REC.
           05  G-ID      PIC 9(4) VALUE 42.
           05  G-AMT     PIC S9(5)V99 VALUE -12.34.
           05  G-PCK     PIC S9(5) COMP-3 VALUE 77.
       01  G-COPY.
           05  G-ID2     PIC 9(4).
           05  G-AMT2    PIC S9(5)V99.
           05  G-PCK2    PIC S9(5) COMP-3.
      *> A group nobody reads whole.
       01  Q-REC.
           05  Q-ROW OCCURS 3 TIMES.
               10  Q-COL OCCURS 4 TIMES PIC S9(5)V99 COMP-3.
               10  Q-SUM PIC S9(7)V99.
           05  Q-ALL     PIC S9(9)V99.
       01  S-NUM         PIC 9(5) VALUE 00730.
       01  T-NUM         PIC 9(5) VALUE 20202.
       01  U-NUM         PIC 9(4) VALUE 7.
       01  V-NUM         PIC 9(3).
       01  K-STATE       PIC 9 VALUE 2.
           88  K-LOW     VALUE 0 1 2.
           88  K-HIGH    VALUE 8 9.
       01  I             PIC 99.
       01  J             PIC 99.
       01  W-TXT         PIC X(12).
       01  W-ED          PIC S9(6)V9 COMP-3.
       PROCEDURE DIVISION.
       MAIN-PARA.
      *> Cut to nothing. (GnuCOBOL shows A-CUT as +00 here, gcobol and
      *> ourobol as -00, so it isn't displayed until something is added.)
           MOVE H-WIDE TO A-CUT
           ADD 1 TO A-CUT
           DISPLAY "CUT " A-CUT
           MOVE H-WIDE TO B-CUT
           DISPLAY "CUT " B-CUT
           MOVE H-WIDE TO C-CUT F-UNS
           DISPLAY "CUT " C-CUT " " F-UNS
           IF A-CUT < 0 DISPLAY "NEG" ELSE DISPLAY "NOT NEG" END-IF
           MOVE 999999999999999999 TO D-BIG
           SUBTRACT 1 FROM D-BIG
           DISPLAY "BIG " D-BIG
           DIVIDE 7 INTO D-BIG
           DISPLAY "BIG " D-BIG
           MOVE -12345678901.7654321 TO E-BIG
           DISPLAY "BIG " E-BIG
           COMPUTE E-BIG = E-BIG / 7
           DISPLAY "BIG " E-BIG
           MOVE R-TXT TO W-TXT
           DISPLAY "RED " W-TXT
           MOVE "000815" TO R-TXT
           ADD 1 TO R-NUM
           DISPLAY "RED " R-NUM
           MOVE G-REC TO G-COPY
           ADD 1 TO G-ID2 G-AMT2 G-PCK2
           DISPLAY "GRP " G-ID2 " " G-AMT2 " " G-PCK2
           PERFORM VARYING I FROM 1 BY 1 UNTIL I > 3
               MOVE 0 TO Q-SUM(I)
               PERFORM VARYING J FROM 1 BY 1 UNTIL J > 4
                   COMPUTE Q-COL(I, J) = (I * 10 - J * 3.25) * 1.5
                   ADD Q-COL(I, J) TO Q-SUM(I) Q-ALL
                   ADD 1 TO G-COUNT
               END-PERFORM
               MOVE Q-SUM(I) TO W-ED
               DISPLAY "ROW " I " " Q-COL(I, 4) " " W-ED
           END-PERFORM
           DISPLAY "ALL " Q-ALL " " G-COUNT
           INSPECT S-NUM REPLACING ALL "7" BY "1"
           ADD 1 TO S-NUM
           DISPLAY "INS " S-NUM
           MOVE 0 TO V-NUM
           INSPECT T-NUM TALLYING V-NUM FOR ALL "02"
           DISPLAY "TAL " V-NUM
           DISPLAY "REF " T-NUM(2:3)
           MOVE U-NUM TO W-TXT
           DISPLAY "ALN " W-TXT "."
           IF U-NUM = "0007" DISPLAY "SAME TEXT" END-IF
           MOVE SPACES TO W-TXT
           STRING U-NUM "/" K-STATE DELIMITED BY SIZE INTO W-TXT
           DISPLAY "STR " W-TXT
           IF K-LOW DISPLAY "LOW" END-IF
           MOVE 9 TO K-STATE
           IF K-HIGH AND NOT K-LOW DISPLAY "HIGH" END-IF
           MOVE "12A" TO W-TXT
           IF U-NUM IS NUMERIC DISPLAY "NUMERIC" END-IF
           MOVE ZEROS TO G-COUNT Q-ALL
           DISPLAY "ZER " G-COUNT " " Q-ALL
           STOP RUN.
