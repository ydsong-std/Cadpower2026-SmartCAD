;;-------------------------------------------------------------------------;;
;; Multy  stretch command

(defun c:MULTI_STRETCH ( / exd a1 a2 ppt ss i ename elist p1 p2 d1 d2 ang p3)
  (cadpl)
  (print ">> Multy  stretch")
  (lisp_init)
  (graphscr)
  (if (not sexd) (setq sexd 200.0))
  (setq exd (getreal (strcat "\n연장 길이 <"
                                (itoa (fix sexd)) ">: ")))	 ;;UNIT_TRANS_REAL
  (if (not exd) (setq exd sexd))
  (setq a1 T)
  (while a1
     (setq a1 (getpoint "\n첫번째 코너: "))
     (if a1
        (progn
           (initget 1)
           (setq a2 (getcorner a1 "\n두번째 코너: "))
           (setq ppt (polar a1 (angle a1 a2) (/ (distance a1 a2) 2)))
           (setq ss (ssget "C" a1 a2))
           (if ss (setq ss (ck_line ss)))
           (if ss
              (progn
                 (setq i -1)
                 (repeat  (sslength ss)
                    (setq ename (ssname ss (setq i (1+ i)))
                          elist (entget ename)
                          p1 (cdr (assoc 10 elist))
                          p2 (cdr (assoc 11 elist))
                          d1 (distance ppt p1)
                          d2 (distance ppt p2))
                    (if (>= d1 d2)
                       (progn
                          (setq ang (angle p1 p2)
                                p3  (polar p2 ang exd)
                                elist (subst (cons 11 p3) (cons 11 p2) elist))
                       )
                       (progn
                          (setq ang (angle p2 p1)
                                p3  (polar p1 ang exd)
                                elist (subst (cons 10 p3) (cons 10 p1) elist))
                       )
                    )
                    (entmod elist)
                 ) ; end repeat
              )
           ) ; end if - ss
        )
     ) ; end if - a1
  ) ; end while - a1
  (setq sexd exd)
  (lisp_reco)
  (princ)
)
(defun ck_line (ss / n e_list e_type temp)
  (setq n 0 temp (ssadd))
  (repeat (sslength ss)
     (setq e_list (entget (ssname ss n)))
     (setq e_type (cdr (assoc 0 e_list)))
     (if (= e_type "LINE")
        (setq temp (ssadd (ssname ss n) temp))
     )
     (setq n (1+ n))
  )
  temp
)
