;;-------------------------------------------------------------------------;;
;; Multy move command

(defun C:MULTI_MOVE ( / movedata pt1 pt2 inp)
  (cadpl)
  (print ">> Multy move")
  (lisp_init)
  (setq inp 0)
  (setvar "OSMODE" 0)
  (setq inp 900.0) ;;UNIT_TRANS
  (print)

(princ "이동<")
(princ inp)
(princ ">:")

  (setq inp (getdist "")) ;;UNIT_TRANS_REAL

  (if (not inp)
     (setq inp 900.0)  ;;UNIT_TRANS
  )

  (setq movedata T)
  (while movedata
     (prompt "\n이동할 객체를 선택: ")
     (setq movedata (ssget))
     (if movedata
        (progn
           (princ "\n기준점: ")
           (setq pt1 (grread))
           (if (= (car pt1) 2)
              (setq pt1 (grread T))
           )
           (setq pt1 (cadr pt1))
           (setq pt2 (getpoint pt1 "\n방향: "))
           (setq pt2 (polar pt1 (angle pt1 pt2) inp))
           (command "move" movedata "" pt1 pt2)
        )
     )
  ) ; end while
  (lisp_reco)
  (princ)
)
(princ)
