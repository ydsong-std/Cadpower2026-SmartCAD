(defun c:OFFSET_MOVE (/ cmd pt1)
  (cadpl)
  (print ">> Offset Move")
  (lisp_init)
  (setvar "cmdecho" 0)
  (if (null dist) (setq dist 30))
  (setq d (getdist (strcat "\n띄울 거리 <" (itoa (fix dist)) ">: ")))
  (if (null d) (setq d dist))
  (setq e T)
  (while e
    (setq e (entsel "\n이동할 객체 선택: "))
   (if e
      (progn
        (setq pt1 (getpoint (cadr e) "\n방향: "))

;
;  offset 할 수 있는지 체크해야 한다.
        (setq ent (entget (car e)))
        (setq flag (chk_poly ent))
        (if (= flag 0)
            (progn 
              (command "offset" d e pt1 "") 
              (command "erase" e "")
            )
            (princ "\n<*ERROR*> 이 객체는 이동할 수 없음..")
        )
;
;
        (setq dist (fix d))

      )
    )
  )
  (lisp_reco)
  (princ)
)


(defun chk_poly (elist / flag)
   (if (/= (cdr (assoc 0 elist)) "INSERT")
      (progn
        (if (/= (cdr (assoc 0 elist)) "DIMENSION")
           (setq flag 0)
           (setq flag 1)
        )
      )
      (setq flag 1)
  )
  flag
)




