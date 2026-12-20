       IDENTIFICATION DIVISION.
       PROGRAM-ID. ASGNAME.
      * ASSIGN TO a name: a word that is no data item is the file name
      * (as a DD name, mapped through DD_name, dd_name and name in the
      * environment), and a data item names the file when it is opened
       ENVIRONMENT DIVISION.
       INPUT-OUTPUT SECTION.
       FILE-CONTROL.
           SELECT RPT ASSIGN TO OUROTSTRPT
               ORGANIZATION IS LINE SEQUENTIAL.
           SELECT ANY-F ASSIGN TO WS-FNAME
               ORGANIZATION IS LINE SEQUENTIAL
               FILE STATUS IS FS.
           SELECT LIT-F ASSIGN TO "dyn2.txt"
               ORGANIZATION IS LINE SEQUENTIAL.
       DATA DIVISION.
       FILE SECTION.
       FD RPT.
       01 RPT-REC                  PIC X(20).
       FD ANY-F.
       01 ANY-REC                  PIC X(20).
       FD LIT-F.
       01 LIT-REC                  PIC X(20).
       WORKING-STORAGE SECTION.
       01 WS-FNAME                 PIC X(30) VALUE "OUROTSTRPT".
       01 FS                       PIC XX.
       01 EOF                      PIC X.
       PROCEDURE DIVISION.
           OPEN OUTPUT RPT
           WRITE RPT-REC FROM "report line 1"
           WRITE RPT-REC FROM "report line 2"
           CLOSE RPT
           OPEN INPUT ANY-F
           DISPLAY "open " FS
           MOVE "N" TO EOF
           PERFORM UNTIL EOF = "Y"
               READ ANY-F
                   AT END MOVE "Y" TO EOF
                   NOT AT END DISPLAY "read: " ANY-REC
               END-READ
           END-PERFORM
           CLOSE ANY-F
           MOVE "dyn2.txt" TO WS-FNAME
           OPEN OUTPUT ANY-F
           WRITE ANY-REC FROM "via the data item"
           CLOSE ANY-F
           OPEN INPUT LIT-F
           READ LIT-F
           DISPLAY "dyn2.txt has: " LIT-REC
           CLOSE LIT-F
           STOP RUN.
