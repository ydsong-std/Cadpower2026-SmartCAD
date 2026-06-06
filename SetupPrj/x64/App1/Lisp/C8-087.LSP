(defun dxf (code elist) (cdr (assoc code elist)))
(defun C:BLOCK_COUNT ( / prmpt frst bpt tbdata ents lname blockif)
  (cadpl)
  (print ">> Block Count")
  (lisp_init)
  (setvar "cmdecho" 0)
  (initget "All Entity")
  (setq blockif (getkword "\nBlock check <All/Entity>: "))
  (if (= blockif "All")
  (progn
      (textscr)
      (setq frst T)
      (while (setq tbdata (tblnext "block" frst))
        (setq ents (ssget "X" (list (cons 2 (dxf 2 tbdata))))
              lname (substr (dxf 2 tbdata) 1 8)
              frst nil)
        (if (/= ents nil)
            (progn
                (princ (strcat "\nBlock 이름: "
                               lname
                               "\nBlock Sec ="
                               (itoa (sslength ents))
                       )
                )
            )
        )
      )
      (getstring "\n아무키나 치세요.")
      (graphscr)
  ))
  (if (= blockif "Entity")
    (progn
      (graphscr)
      (princ "\nBlock 객체를 선택...")
      (setq Sel_Obj (SSGET)
            Sel_len (sslength Sel_Obj)
            L_i 0   L_j 0)
      (repeat Sel_len
        (setq ent_i (ssname Sel_Obj L_i))
        (if ent_i
          (progn
            (setq ent_i (cdr (assoc 0 (entget ent_i))))
            (if (= ent_i "INSERT") (setq L_i (1+ L_i)) (ssdel (ssname Sel_Obj L_i) Sel_Obj))
          )
        )
      )

      (setq Sel_obj Sel_obj)
      (setq Sel_len (sslength Sel_Obj) L_i 0 L_j 0)
      (setq blck '())
      (repeat Sel_len
        (setq ent_i (ssname Sel_Obj L_i))
        (if ent_i
          (progn
            (setq ent_i (cdr (assoc 2 (entget ent_i))))
            (setq blif (member ent_i blck))
            (if (= (type blif) 'LIST)
              (progn
                (ssdel (ssname Sel_Obj L_i) Sel_Obj)
              )
              (progn
                (setq blname (cdr (assoc 2 (entget (ssname Sel_Obj L_i)))))
                (setq L_i (1+ L_i))
                (if (/= blname nil)
                  (progn
                    (textscr)
                    (setq ents (ssget "X" (list (cons 2  blname))))
                    (if (/= ents nil)
                      (princ (strcat "\nBlock 이름: " blname
                                     "\nBlock Sec =" (itoa (sslength ents))))
                    )
                  )
                )
                (if ent_i (setq blck (append blck (list ent_i))) (stop))
              )
            )
          )
        )
        (setq L_i (1+ L_i))
      )
      (getstring "\n아무키나 치세요.")
      (graphscr)
    )
  )
  (lisp_reco)
  (princ)
)
