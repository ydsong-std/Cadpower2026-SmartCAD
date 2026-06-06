;;-------------------------------------------------------------------------;;
;; Multy extend command

(defun c:MULTI_EXTEND ( / be pt pt1 pt2 pt_list ess)
   (cadpl)
   (print ">> Multy extend")
   (lisp_init)
   (setq be T)
   (while be
      (prompt "\n경계선을 선택하시오...")
      (terpri)
      (setq sel (ssget))
      (if (not sel)
         (progn
            (setq pt1 (getpoint "\n경계선의 첫번째 점: "))
            (if pt1
               (progn
                  (setq pt2 T pt_list (list pt1))
                  (while pt2
                     (setq pt2 (getpoint pt1 "\n경계선의 두번째 점: "))
                     (if pt2
                        (progn
                           (grdraw pt1 pt2 7 0)
                           (setq pt_list (cons pt2 pt_list))
                           (setq pt1 pt2)
                        )
                     )
                  )
                  (command "pline")
                  (foreach n pt_list (command n))
                  (command "")
                  (setq sel (entlast) ess sel)
               )
               (setq sel nil)
            )
         )
      )
      (setq be sel)
      (if be
         (progn
            (setq pt T)
            (while pt
               (prompt "\n연장할 객체를 선택하시오...")
               (setq pt (getpoint "\n시작점: "))
               (if pt
                  (progn
                     (initget 1)
                     (setq pt1 pt pt2 T pt_list (list pt))
                     (while pt2
                        (setq pt2 (getpoint pt1 "\n다음점: "))
                        (if pt2
                           (progn
                              (grdraw pt1 pt2 7 1)
                              (setq pt_list (append pt_list (list pt2)))
                              (setq pt1 pt2)
                           )
                        )
                     )
                     (command "extend" be "" "f")
                     (foreach n pt_list (command n))
                     (command "")
                     (command "")
                     (redraw)
                  ) ; end progn
               ) ; end if - pt
            ) ; end while - pt
            (if ess (command "erase" ess ""))
         ) ; end progn
      ) ; end if - be
   ) ; end while - be
   (lisp_reco)
   (princ)
) ; end me ()

;;-------------------------------------------------------------------------;;