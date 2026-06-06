;;-------------------------------------------------------------------------;;
;; Multy break command
(defun *merr* (msg)
  (setq *error* m:err m:err nil)
  (princ)
)

(defun *merrmsg* (msg)    
  (if (/= msg "Error")
     (progn
        (princ (strcat "\nError: " msg))
        (setq n 0)
        (repeat (sslength ss)
           (redraw (ssname ss n) 4)
           (setq n (1+ n))
        )
     )
  )
  (setq *error* m:err m:err nil)
  (princ)
)        

(defun C:MULTI_BREAK2 (/ ss pt1 pt2 no ename inp ll)
  (cadpl)
  (print ">> Multy break");
  (lisp_init)
  (graphscr)
  (setq m:err *error* *error* *merrmsg*)
  (initget "Y N  ")
  (setq inp (getkword "\n중심선 레이어도 적용하시겠습니까 ? Y/<N>: "))
  (if (not inp) (setq inp "N"))
  (if (= inp "N") (setq ll (setlayer "C01")))
  (setq pt1 T)
  (while pt1
     (setq pt1 (getpoint "\n첫번째 점: "))
     (if pt1
        (progn
           (initget 1)
           (setq pt2 (getcorner pt1 "\n두번째 점 : "))
           (if ll
              (setq ss (ssget "c" pt1 pt2 (list (cons -4 "<NOT")
                                  (cons 8 ll) (cons -4 "NOT>"))))
              (setq ss (ssget "c" pt1 pt2))
           )
           (if ss
              (progn
                 (setq no 0)
                 (repeat (sslength ss)
                    (setq ename (ssname ss no))
                    (command "break" ename pt1 pt2)
                    (setq no (1+ no))
                 )
              )
           )
        )
     )
  ) ; end while - pt1
  (lisp_reco)
  (setq *error* m:err)
  (princ)
)

(defun C:MULTI_BREAK (/ p1 p2 ss sno pt1 pt2 no x inp ll n)    
  (cadpl)
  (print ">> Multy Break")  
  (lisp_init)
  (setq m:err *error* *error* *merrmsg*)
  (initget "Y N  ")
  (setq inp (getkword "\n중심선 레이어도 적용하시겠습니까 ? Y/<N>: "))
  (if (not inp) (setq inp "N"))
  (if (= inp "N") (setq ll (setlayer "C01")))
  (setq p1 T)
  (setq p1 T)
  (while p1
     (setq p1 (getpoint "\n첫번째 점: "))
     (if p1
        (progn
           (initget 1)
           (setq p2 (getcorner p1 "\n두번째 점: "))
           (if ll
              (setq ss (ssget "c" p1 p2 (list (cons -4 "<NOT")
                                  (cons 8 ll) (cons -4 "NOT>"))))
              (setq ss (ssget "c" p1 p2))
           )
        )
        (setq ss nil)
     )
     (if (and ss (> (sslength ss) 0))
        (progn
           (setq n 0)
           (repeat (sslength ss)
              (redraw (ssname ss n) 3)
              (setq n (1+ n))
           )
           (setq sno (sslength ss))
           (setq pt1 (getpoint "\n첫번째 점: "))
           (setq pt2 (getpoint pt1 "\n두번째 점: "))
           (setq no 0)
           (repeat sno
              (setq x (ssname ss no))
              (command "break" x pt1 pt2)
              (setq no (1+ no))
           )
        )
     )
  )
  (lisp_reco)
  (setq *error* m:err)
  (princ)
)

;;-------------------------------------------------------------------------;;
