;;-------------------------------------------------------------------------;;

(defun c:MULTI_STRETCH2 ( / pdm ext1 pt1 pt2 ssc ssw st_pt num comp
                 comp_sp elist sp ep temp ang dist etype n ss nep)
   (graphscr)
   (cadpl)
   (print ">> Multi Stretch2")
   (lisp_init)
   (setvar "cmdecho" 0)
   (setq pdm (getvar "pdmode"))
   (setvar "pdmode" 0)
   (if (not ext)
      (setq ext 500)
   )
   (setq ext1 (getdist (strcat "\n신축 길이" "<" (rtos ext) "> : ")))
   (if (not ext1)
      (setq ext1 ext)
   )
   (setq ext ext1)
   (setq pt1 T)
   (while pt1
      (setq pt1   (getpoint "\n첫번째 코너: "))
      (if pt1
         (progn
            (setq pt2   (getcorner pt1 "\n두번째 코너: ")
                  ssc   (ssget "c" pt1 pt2)
                  ssw   (ssget "w" pt1 pt2)
                  st_pt (getpoint "\n방향: ")
                  num   -1
            )
            (if ssw
               (progn
                  (if (/= (sslength ssw) (sslength ssc))
                     (repeat (sslength ssw)
                        (setq num (1+ num))
                        (setq ssc (ssdel (ssname ssw num) ssc))
                     )
                  )
                  (setq n 0 ss ssc)
                  (repeat (sslength ss)
                     (setq etype (cdr (assoc 0 (entget (ssname ss n)))))
                     (if (/= etype "LINE")
                        (setq ssc (ssdel (ssname ss n) ssc))
                     )
                     (setq n (1+ n))
                  )
                  (if (/= (sslength ssc) 0)
                     (progn
                        (setq comp (entget (ssname ssw 0)))
                        (setq comp_sp (cdr (assoc 10 comp)))
                        (setq elist (entget (ssname ssc 0)))
                        (setq sp (cdr (assoc 10 elist)))
                        (setq ep (cdr (assoc 11 elist)))
                        (if (< (distance comp_sp sp) (distance comp_sp ep))
                           (setq temp sp sp ep ep temp)
                        )
                        (if (< (distance sp ep) (distance sp st_pt))
                           (setq ang (angle sp ep))
                            (setq ang (angle ep sp))
                        )
                        (setq dist (strcat "@" (rtos ext 2 2)
                                           "<" (rtos (rtd ang) 2 2)))
                        (if (= (sslength ssw) (sslength ssc))
                           (command "move"    (ssget "c" pt1 pt2) "" pt1 dist)
                           (command "stretch" (ssget "c" pt1 pt2) "" pt1 dist)
                        )
                     )
                     (progn
                        (princ "\n<*ERROR*> 선을 선택해 주십시요.")
                        (setq pt1 nil)
                     )
                  ) ; end if - ssc
               ) ; end progn
               (progn
                  (setq n 0 ss ssc)
                  (repeat (sslength ss)
                     (setq elist (entget (ssname ss n)))
                     (setq etype (cdr (assoc 0 elist)))
                     (if (= etype "LINE")
                        (progn
                           (setq sp (cdr (assoc 10 elist)))
                           (setq ep (cdr (assoc 11 elist)))
                           (command "point" sp)
                           (if (ssget "w" pt1 pt2)
                              (setq temp sp sp ep ep temp)
                           )
                           (command "erase" "l" "")
                           (if (< (distance sp ep) (distance sp st_pt))
                              (setq ang (angle sp ep))
                              (setq ang (angle ep sp))
                           )
                           (setq nep (polar ep ang ext))
                           (setq elist (subst (cons 11 nep)
                                              (assoc 11 elist) elist))
                           (setq elist (subst (cons 10 sp)
                                              (assoc 10 elist) elist))
                           (entmod elist)
                        ) ; end progn - LINE
                        (setq ssc (ssdel (ssname ss n) ssc))
                     ) ; end if - LINE
                     (setq n (1+ n))
                  ) ; end repeat
               ) ; end progn
            ) ; end if - ssw
         ) ; end progn
        (princ "\n선택된 개체가 없습니다.")
      ) ; end if - pt1
   ) ; end while - pt1
   (setvar "pdmode" pdm)
   (lisp_reco)
   (princ)
) ; end ms2 ()
