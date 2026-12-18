       IDENTIFICATION DIVISION.
       PROGRAM-ID. TABLES.
      * OCCURS on groups and elementary items, nested, with
      * subscripts that are literals, names and name +/- literal
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       01 TBL.
           05 ENT OCCURS 5.
               10 E-NAME           PIC X(4).
               10 E-VAL            PIC 9(3).
               10 E-SUB OCCURS 3   PIC 9.
       01 VEC.
           05 V OCCURS 10          PIC S9(4).
       01 I                        PIC 99.
       01 J                        PIC 99.
       01 TOTAL                    PIC 9(5) VALUE 0.
       PROCEDURE DIVISION.
       MAIN-PARA.
           PERFORM VARYING I FROM 1 BY 1 UNTIL I > 5
               MOVE "ITEM" TO E-NAME(I)
               COMPUTE E-VAL(I) = I * 10
               PERFORM VARYING J FROM 1 BY 1 UNTIL J > 3
                   COMPUTE E-SUB(I, J) = I + J
               END-PERFORM
           END-PERFORM
           MOVE "LAST" TO E-NAME(5)
           PERFORM VARYING I FROM 1 BY 1 UNTIL I > 5
               DISPLAY E-NAME(I) " " E-VAL(I) " " E-SUB(I 1)
                   E-SUB(I 2) E-SUB(I 3)
           END-PERFORM
           DISPLAY TBL
           PERFORM VARYING I FROM 10 BY -1 UNTIL I < 1
               COMPUTE V(I) = I * I - 50
           END-PERFORM
           MOVE 1 TO I
           PERFORM UNTIL I > 9
               ADD V(I + 1) TO TOTAL
               ADD 1 TO I
           END-PERFORM
           DISPLAY TOTAL
           DISPLAY V(I - 8) " " V(10)
           STOP RUN.
