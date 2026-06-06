;;-------------------------------------------------------------------------;;
;; Multy trim command

(defun c:Multi_Trim ( / inp ce ss pt pt1 pt2 pt_list ess ll)
   (cadpl)
   (print ">> Multy Trim")
   (lisp_init)
   (setvar "cmdecho" 0)
   
   (initget "Y N  ")
   (setq inp (getkword "\n중심선 레이어도 포함하시겠습니까 ? Y/<N>: "))
   (if (not inp) (setq inp "N"))
   (if (= inp "N") (setq ll (setlayer "C01")))
   (setq ce T)
   (while ce
      (princ "\n자르기할 선 선택...")
      (setq sel (ssget))
      (if (not sel)
         (progn
            (setq pt1 (getpoint "\n자르기할 첫번째 점: "))
            (if pt1
               (progn
                  (setq pt2 T pt_list (list pt1))
                  (while pt2
                     (setq pt2 (getpoint pt1 "\n자르기할 두번째 점: "))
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
      (setq ce sel)
      (if ce
         (progn
            (setq pt T)
            (while pt
              (prompt "\n자를 객체 선택..")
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
                     (if ll (command "layer" "off" ll "y" ""))
                     (command "trim" ce "" "f")
                     (foreach n pt_list (command n))
                     (command "")
                     (command "")
                     (if ll (command "layer" "on" ll ""))
                     (redraw)
                  ) ; end progn
               ) ; end if - pt
            ) ; end while - pt
            (if ess (command "erase" ess ""))
         ) ; end progn
      ) ; end if - ce
   ) ; end while - ce
   (lisp_reco)
   (princ)
) ; end mt ()
(princ)