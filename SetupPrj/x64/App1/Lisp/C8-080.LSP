;;-------------------------------------------------------------------------;;
;; Layer change offset
;; 1994. 2. 22.

;(defun c:LAYER_CHANGE_OFFSET ( / la ent)
;   (cadpl)
;   (print ">> Layer Change Offset")
;   (lisp_init)
;   (setvar "cmdecho" 0)
;   (setq cu_ola (getvar "clayer"))
;   (if (null o_dist) (setq o_dist 1.0))
;   (setq o_d (getdist (strcat
;         "\n띄울 거리<" (rtos o_dist 2 2) ">: ")))
;   (if (null o_d) (setq o_d o_dist))
;   (setq temp "lco")
;   (princ "\n...선택 대화상자[Enter/Space]...")
;   (setq ent (entsel "\n기준 레이어: "))
;   (if ent
;      (setq la (cdr (assoc 8 (entget (car ent)))))
;      (setq la (car (get_layer "LAYER" cu_ola "S")))
;   ) ; end if - ename
;   (if la (ch_off la))
;   (setq o_dist o_d)
;   (lisp_reco)
;   (princ)
;)

(defun c:CUR_LAYER_CHANGE_OFFSET (/ o_d)
   (cadpl)
   (print ">> Current Layer Change Offset")
   (lisp_init)
   (setq cu_ola (getvar "clayer"))
   (if (null o_dist) (setq o_dist 1.0))
   (setq o_d (getdist (strcat
         "\n띄울거리<" (rtos o_dist 2 2) ">: ")))
   (if (null o_d) (setq o_d o_dist))
   (if cu_ola (ch_off cu_ola))
   (setq o_dist o_d)
   (lisp_reco)
   (prin1)
)

(defun ch_off (la / obj s_pt ename elist)
   (if la
      (progn
         (princ (strcat "\n" la " layer로 변경됨."))
         (setq obj T)
         (while obj
            (setq obj (entsel "\n띄울 개체 선택: "))
            (if obj
               (progn
                  (setq s_pt (getpoint "\n방향: "))
                  (if s_pt
                     (progn
                        (command "offset" o_d obj s_pt "")
                        (setq ename (entlast))
                        (setq elist (entget ename))
                        (setq elist (subst (cons 8 la) (assoc 8 elist) elist))
                        (entmod elist)
                     )
                  ) ; end if - s_pt
               ) ; end progn
            ) ; end if
         ) ; end while - obj
      )
   ) ; end if - la
)
;;-------------------------------------------------------------------------;;
(princ)
