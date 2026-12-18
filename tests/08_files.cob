       IDENTIFICATION DIVISION.
       PROGRAM-ID. FILES.
      * LINE SEQUENTIAL write, read back, FILE STATUS
       ENVIRONMENT DIVISION.
       INPUT-OUTPUT SECTION.
       FILE-CONTROL.
           SELECT OUT-F ASSIGN TO "test.txt"
               ORGANIZATION IS LINE SEQUENTIAL
               FILE STATUS IS FS.
       DATA DIVISION.
       FILE SECTION.
       FD OUT-F.
       01 REC                      PIC X(20).
       01 REC2.
           05 R-KEY                PIC X(3).
           05 R-REST               PIC X(17).
       WORKING-STORAGE SECTION.
       01 FS                       PIC XX.
       01 EOF                      PIC X VALUE "N".
       01 CNT                      PIC 99 VALUE 0.
       01 LINE-IN                  PIC X(20).
       PROCEDURE DIVISION.
       MAIN-PARA.
           OPEN OUTPUT OUT-F
           DISPLAY "open " FS
           MOVE "first line" TO REC
           WRITE REC
           MOVE "ABCsecond" TO REC2
           WRITE REC2
           WRITE REC FROM "   indented  "
           CLOSE OUT-F
           OPEN EXTEND OUT-F
           MOVE "appended" TO REC
           WRITE REC
           CLOSE OUT-F
           OPEN INPUT OUT-F
           PERFORM UNTIL EOF = "Y"
               READ OUT-F INTO LINE-IN
                   AT END
                       MOVE "Y" TO EOF
                       DISPLAY "eof " FS
                   NOT AT END
                       ADD 1 TO CNT
                       DISPLAY CNT " [" LINE-IN "] " R-KEY
               END-READ
           END-PERFORM
           CLOSE OUT-F
           STOP RUN.
