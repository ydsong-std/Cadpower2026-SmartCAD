;; Automatic vpoint change

(defun c:3d_av ()
   (defun av_main ( / ssize_x ssize_y vcenter vsize_x vsize_y
                      ll dy p1 p2 p3 cdist c1 c2 c3 c4 ip inp ang yn)
      (setvar "tilemode" 0)
      (command "pspace")
      (if (> (sslength (ssget "x")) 2)
         (progn
            (princ "\nDrawing entities already exist in the paper space.")
            (initget "No Yes  ")
            (setq ny (getkword "\n삭제 할까요? <(Y)es>/(N)o: "))
            (if (not ny) (setq ny "Yes"))
            (if (= ny "Yes") (command "erase" "all" ""))
         )
      )
   ;; Change paper space, decide to viewports size by current screen size.
      (command "ucs" "w")
      (setq ssize_x (car  (getvar "screensize"))) ; screen x resolution
      (setq ssize_y (cadr (getvar "screensize"))) ; screen y resolution
      (setq vcenter (getvar "viewctr"))           ; cur_view center pnt
      (setq vsize_y (getvar "viewsize"))   ; current view y size
      (setq vsize_x (/ (* ssize_x vsize_y) ssize_y)) ; view x size
      (setq ll (polar (polar vcenter (dtr 180) (/ vsize_x 2))
                      (dtr 270) (/ vsize_y 2)))
      (setq dy (/ vsize_y 10.0))
      (setq p1 (polar ll (dtr 90) dy)
            p2 (polar p1 (dtr 0) (* vsize_x 0.8))
            p3 (polar p2 (dtr 90) (* vsize_y 0.8))
      )
      (setq cdist (/ (* vsize_y 0.8) 3.0))
      (setq c1 (polar p2 (dtr 90) (/ cdist 2.0))
            c2 (polar p2 (dtr 0) (/ cdist 2.0))
            c3 (polar c1 (dtr 0) cdist)
            c4 (polar c2 (dtr 90) cdist)
      )
      (setvar "osmode" 0)
      (setvar "orthomode" 0)
      (setvar "snapmode" 0)
      (command "line" c1 c3 "")
      (command "line" c2 c4 "")
      (setq ip (inters c1 c3 c2 c4))
      ;; Make viewport
      (command "mview" p1 p3)
      (command "mspace")
      (command "plan" "w")
      (setq loop T)
      (while loop
         (command "pspace")
         (if (not @ua) (setq @ua 30.0))
         (setq inp (getreal (strcat "\nXY Plan으로부터의 각도<"
                      (rtos @ua 2 2) ">: ")))
         (if inp (setq @ua inp))
         (setq pt (getpoint "\n관찰점: " ip))
         (if pt
            (progn
               (setq ang (rtd (angle ip pt)))
               (command "mspace")
               (command "vpoint" "r" ang @ua)
               (initget "Y N  ")
               (setq yn
                 (getkword "\n현재 View 유지 Y/<N>: "))
               (if (not yn) (setq yn "N"))
               (if (= yn "Y")
                  (setq loop nil)
               )
            )
            (setq loop nil)
         )
      )
      (command "pspace")
      (command "erase" "all" "")
      (setvar "tilemode" 1)
      (if ang (command "vpoint" "r" ang @ua))
   )

   (cadpl) 
   (print ">> Automatic vpoint change")
   (lisp_init)
   (av_main)
   (lisp_reco)
   (princ)
)