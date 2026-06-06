;;-------------------------------------------------------------------------;;
;; Explode the mirrored block.
;; Main Program

(defun c:Mirror_Explode ()
   ;; main function.
   (defun mie_main ( / ent emark enext ename elist etype x y z flag)
      (setq ent T)
      (while ent
         (setq emark (entlast))
         (if emark
            (progn
               (setq enext (entnext emark))
               (while enext
                  (setq emark enext)
                  (setq enext (entnext emark))
               )
               (setq ent (entsel "\nSelect mirred block: "))
               (if ent
                  (progn
                     (setq ename (car ent))
                     (setq elist (entget ename))
                     (setq etype (cdr (assoc 0 elist)))
                     (if (= etype "INSERT")
                        (progn
                           (setq x (cdr (assoc 41 elist))
                                 y (cdr (assoc 42 elist))
                                 z (cdr (assoc 43 elist))
                           )
                           (if (and (= (abs x) (abs y)) (= (abs y) (abs z)))
                              (if (and (< x 0.0) (> y 0.0) (> z 0.0))
                                 (make elist emark ent)
                                 (command "explode" ent)
                              )
                              (princ "\nThis block is different x, y scale factor.")
                           )
                        )
                        (princ "\n<*ERROR*> Not a block reference.")
                     ) ; end if - INSERT
                  )
                  (princ "\n<*ERROR*> No object found.")
               ) ; end if - ent
            ) ; end progn
            (progn
               (princ "\n<*ERROR*> Drawing entity does not exist.")
               (setq ent nil)
            )
         ) ; end if - entlast
      ) ; end while - ent
   ) ; end mie_main ()

   ;;----------------------------------------------------------------------;;
   (defun make (elist emark ent / pnt scf ang bname ss emark)
      (setq pnt   (cdr (assoc 10 elist))
            scf   (cdr (assoc 42 elist))
            ang   (cdr (assoc 50 elist))
            bname (cdr (assoc 2  elist))
      )
      (command "erase" ent "")
      (command "insert" (strcat "*" bname)           ; Explode insert
                pnt scf (/ (* ang 180.0) pi))
      (setq ss (ssadd))
      (while (entnext emark)
         (ssadd (setq emark (entnext emark)) ss)
      )
      (setvar "blipmode" 0)
      (command "mirror" ss "" pnt (polar pnt (+ ang (* pi 0.5)) 1.0) "y")
   ) ; end make ()

   (cadpl)
   (princ "\n>> Mirror Block Explode")
   (lisp_init)
   (setvar "highlight" 0)
   (mie_main)
   (lisp_reco)
   (princ)
) ; end c:mbe

;;-------------------------------------------------------------------------;;