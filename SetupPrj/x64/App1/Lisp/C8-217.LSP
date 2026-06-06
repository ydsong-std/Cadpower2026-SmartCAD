;; Multi face

(defun c:3d_mfc ( / pt pt_list n inp ent ename elist)
   (cadpl)
   (lisp_init)
   (print ">> Multi face")
   (setq pt_list nil)
   (if (not @inp1) (setq @inp1 "P"))
   (initget "P S  ")
   (setq inp (getkword (strcat "\nPoint/Select <" @inp1 ">: ")))
   (if inp (setq @inp1 inp))
   (cond
      ((= @inp1 "P")
         (setvar "osmode" 32)
         (setq pt (getpoint "\n위치: "))
         (while pt
            (setq pt_list (append pt_list (list pt)) pt1 pt)
            (setq pt (getpoint "\n위치: " pt1))
            (if pt (grdraw pt1 pt 7))
         )
      )
      ((= @inp1 "S")
         (setq ent (entsel "\nSelect Pline: "))
         (if ent
            (progn
               (setq ename (car ent))
               (setq elist (entget ename))
               (if 
               (OR
               	(= (cdr (assoc 0 elist)) "POLYLINE")
               	(= (cdr (assoc 0 elist)) "LWPOLYLINE")
               )
                  (progn
                     (setq ename (entnext ename))
                     (setq elist (entget ename))
                     (while (= (cdr (assoc 0 elist)) "VERTEX")
                        (setq pt (cdr (assoc 10 elist)))
                        (setq pt_list (append pt_list (list pt)))
                        (setq ename (entnext ename))
                        (setq elist (entget ename))
                     )
                  )
                  (princ "\n<*ERROR*> Entity is not pline.")
               )
            )
         )
      )
   ) ; end cond
   (if pt_list
      (progn
         (command "pface")
         (foreach n pt_list (command n))
         (command "")
         (setq n 0)
         (repeat (length pt_list) (command (setq n (1+ n))))
         (command "" "")
      )
   )
   (lisp_reco)
   (princ)
)
