       IDENTIFICATION DIVISION.
       PROGRAM-ID. HEXLITS.
      * X"..." literals: two hex digits to a byte, any byte at all
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       01 A                        PIC X(3) VALUE X"414243".
       01 B                        PIC X(4) VALUE x'6162'.
       01 C                        PIC X(5) VALUE ALL X"2D".
       01 NUL                      PIC X VALUE X"00".
       01 KIND                     PIC X VALUE X"01".
           88 KIND-ONE             VALUE X"01".
           88 KIND-TWO             VALUE X"02" X"03".
       01 Q                        PIC X(4).
       01 BY4                    PIC X(4).
       01 TXT                      PIC X(12) VALUE "AB;CD;EF".
       01 P1                       PIC X(4).
       01 P2                       PIC X(4).
       01 CNT                      PIC 99 VALUE 0.
       01 N                        PIC 9(4) VALUE 0.
       01 NR REDEFINES N           PIC X(4).
       PROCEDURE DIVISION.
           DISPLAY A "|" B "|" C "|"
           DISPLAY X"48656C6C6F2C20776F726C64"
           MOVE X"225C2227" TO Q
           DISPLAY Q
           IF NUL = X"00"
               DISPLAY "NUL is X'00'"
           END-IF
           IF NUL = LOW-VALUE
               DISPLAY "NUL is LOW-VALUE"
           END-IF
           IF KIND-ONE
               DISPLAY "kind one"
           END-IF
           SET KIND-TWO TO TRUE
           IF KIND = X"02"
               DISPLAY "kind two is X'02'"
           END-IF
           MOVE X"7F80FEFF" TO BY4
           IF BY4(1:1) < BY4(2:1) AND BY4(3:1) < BY4(4:1)
               DISPLAY "bytes above 7F sort high"
           END-IF
           IF BY4(4:1) = HIGH-VALUE
               DISPLAY "X'FF' is HIGH-VALUE"
           END-IF
           MOVE X"30313233" TO NR
           ADD 1 TO N
           DISPLAY N
           INSPECT TXT REPLACING ALL X"3B" BY X"2C"
           DISPLAY TXT
           UNSTRING TXT DELIMITED BY X"2C" INTO P1 P2
           DISPLAY P1 "/" P2
           INSPECT TXT TALLYING CNT FOR ALL X"43"
           DISPLAY CNT
           EVALUATE KIND
               WHEN X"01"
                   DISPLAY "one"
               WHEN X"02"
                   DISPLAY "two"
               WHEN OTHER
                   DISPLAY "other"
           END-EVALUATE
           MOVE X"09" TO Q
           DISPLAY "[" Q "]"
           STOP RUN.
