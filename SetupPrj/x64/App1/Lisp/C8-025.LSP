;;-------------------------------------------------------------------------;;
;; Multy offset command

(defun C:MULTI_OFFSET ( / ent spt tdist dist)
  (cadpl)
  (print ">> Multy Offset")
  (lisp_init)
  (setq ent T)
  (while ent
     (setq tdist 0
           ent   (entsel "\n객체 선택: "))
     (if ent
        (progn
           (setq spt (upoint 1 "" "방향" nil (cadr ent)))
           (while (and (setq dist (mo_udist 1 ""
                             "거리" dist nil))
                       (/= dist 0.0))
              (setq tdist (+ tdist dist))
              (command "offset" tdist ent spt "")
           )
        )
     ) ; end if - ent
  ) ; end while
  (lisp_reco)
  (princ)
) ; end mo ()

(defun upoint (bit kwd msg def bpt / inp)
  (if def
    (setq pts (strcat (rtos (car def)) "," (rtos (cadr def))
                      (if (and (caddr def) (= 0 (getvar "flatland")))
                        (strcat "," (rtos (caddr def)))
                        ""
                      )
              )
           msg (strcat "\n" msg "<" pts ">: ")
           bit (* 2 (fix (/ bit 2)))
     )
     (setq msg (strcat "\n" msg ": "))
  )
  (initget bit kwd)
  (setq inp (if bpt (getpoint msg bpt) (getpoint msg)))
  (if inp inp def)
) ; end upoint ()

(defun mo_udist (bit kwd msg def bpt / inp)
  (if def (setq msg (strcat "\n" msg "<" (rtos def) ">: ")
                bit (* 2 (fix (/ bit 2))))
          (setq msg (strcat "\n" msg ": ")))
  (initget bit kwd)
  (setq inp (if bpt (getdist msg bpt) (getdist msg)))
  (if inp inp def)
) ; end mo_udist ()

;;-------------------------------------------------------------------------;;
