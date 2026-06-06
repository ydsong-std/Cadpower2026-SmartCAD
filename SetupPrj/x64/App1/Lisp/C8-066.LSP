(defun C:Text_Str_Mod ( / ans p l n e os as ns st s nsl osl sl si chf chm cont sn bfont)
  (cadpl)
  (print ">> Text String Modify")
  (lisp_init)
  (setvar "cmdecho" 0)
  (setq chm 0 p (ssget))            ; Select objects
  (if p
    (progn                      ; If any objects selected
      (setq sn (cdr (assoc 7 (entget (ssname p 0)))))
      (setq bfont (cdr (assoc 4 (tblsearch "style" sn))))
      (if (and (= (type getstrh) 'EXSUBR) (= (wcmatch (getvar "acadver") "13*") nil))
            (setq ans "Jinhangul")
            (setq ans "Autocad")
      )
      (setq cont t)
      (while cont
        (cond
         ((= ans "Jinhangul")
          (setq osl (strlen (setq os (hanKeystr nil "\nOld string: "))))
         )
         ((or (= ans "Autocad") (not ans))
          (setq osl (strlen (setq os (getstring t "\nOld string: "))))
         )
        )
        (if (= osl 0)
           (princ "\nNull input invalid")
           (setq cont nil)
        )
      )
      (cond
       ((= ans "Jinhangul")
        (setq nsl (strlen (setq ns (hanKeystr nil "\nNew string: "))))
       )
       ((or (= ans "Autocad") (not ans))
        (setq nsl (strlen (setq ns (getstring t "\nNew string: "))))
       )
      )
      (if (= nsl 0) (setq ns " "))
      (setq l 0 n (sslength p))
      (while (< l n)                 ; For each selected object...
        (if (= "TEXT"                ; Look for TEXT entity type (group 0)
                (cdr (assoc 0 (setq e (entget (ssname p l))))))
            (progn
               (setq chf nil si 1)
               (setq s (cdr (setq as (assoc 1 e))))
               (while (= osl (setq sl (strlen
                             (setq st (substr s si osl)))))
                  (if (= st os)
                      (progn
                        (setq s (strcat (substr s 1 (1- si)) ns
                                        (substr s (+ si osl))))
                        (setq chf t)    ; Found old string
                        (setq si (+ si nsl))
                      )
                      (setq si (1+ si))
                  )
               )
               (if chf (progn        ; Substitute new string for old
                  (setq e (subst (cons 1 s) as e))
                  (entmod e)         ; Modify the TEXT entity
                  (setq chm (1+ chm))
               ))
            )
         )
         (setq l (1+ l))
     )
  ))
  (princ "\nChanged... : ")                ; Print total lines changed
  (princ chm)
  (princ " text lines.")
  (terpri)
  (lisp_reco)
  (princ)
)
(princ)
