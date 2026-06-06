;; WALKTHROUGH  --   Main walk-through generation command

;; Error Processing Program
(defun ani_err (st)
   (setvar "BLIPMODE" blippo)
   (setvar "cmdecho" 1)
   (if ent_flag (entdel (car enn)))
   (setq *error* old_err)
   (princ "\n<*ERROR*> ")
   (princ st)
   (prin1)
)

(defun c:3d_ani ( / ani_id ani_next dspt_lst)
   (cadpl)
   (lisp_init)
   (print ">> Walking Through")
   (setq old_err *error* *error* ani_err)
   (setvar "cmdecho" 0)
   (setq blippo (getvar "blipmode"))
   (setq ani_id (load_dialog "ani.dcl"))
   (setq dspt_lst '("hi" "sd" "wi"))
   (if (< ani_id 0) (exit))
   (setq ani_next 5)
   (while (> ani_next 0)
      (if (not (new_dialog "ani" ani_id)) (exit))
	  (dft_dcl)
     (mode_tile "baname" 2)
      (action_tile "baname" "(setq @baname (ai_strtrim $value))")
     (foreach n dspt_lst (action_tile n "(setq @dspt $key)"))
      (action_tile "lense"  "(setq @lense (ck_num $value)))")
      (action_tile "iz"     "(setq @iz (ck_num $value))")
      (action_tile "fz"     "(setq @fz (ck_num $value))")
      (action_tile "dtime"  "(setq @dtime (ck_num $value))")
      (action_tile "np"     "(setq @np (ck_num $value))")
      (setq ani_next (start_dialog))
      (if (= ani_next 1)
         (if (and @baname
                 (and (> (strlen @baname) 0) (< (strlen @baname) 7)))
            (if (findfile (strcat @baname ".scr"))
               (progn
                  (if (not (new_dialog "ani_exist" ani_id)) (exit))
                  (action_tile "yes" "(done_dialog 3)")
                  (action_tile "no"  "(done_dialog 4)")
                  (if (= (start_dialog) 3)
                     (progn
                        (make_ani)
                        (setq ani_next 0)
                     )
                  )
               )
               (progn
                  (make_ani)
                  (setq ani_next 0)
               )
            )
            (alert "Invalid file name.")
         )
      )
   ) ; end while
   (unload_dialog ani_id)
   (command "LAYER" "SET" slayer "")
   (setvar "cmdecho" 1)
   (setq *error* old_err)
   (setvar "BLIPMODE" blippo)
   (lisp_reco)
   (princ)
)

;; Initialize Dialog Box
   (defun dft_dcl ()
      (if @baname (set_tile "baname" @baname))
      (if (not @dspt)  (setq @dspt "hi"))
      (if (not @lense) (setq @lense 35))
      (if (not @iz)    (setq @iz 1500.0))
      (if (not @fz)    (setq @fz 5000.0))
      (if (not @dtime) (setq @dtime 1))
      (if (not @np)    (setq @np 10))
      (set_tile @dspt "1")
      (set_tile "lense" (itoa @lense))
	  (setq aa @iz)
      (set_tile "iz" (itoa (fix aa)) ) 
      (set_tile "fz"  (itoa (fix @fz)))
      (set_tile "dtime" (rtos @dtime 2 1))
      (set_tile "np" (itoa @np))
   )

;; Check number
   (defun ck_num (num / )
      (if (numberp (read num))
         (setq num (read num))
         (setq num nil)
      )
      num
   )

;; Make animation
(defun make_ani ( / prcd ep ss tde z slayer pernt tangle aitem
                    sld_list en pelev tcn zval input fnum)
   (setq prcd t)
   (command "ucs" "w")
   (while prcd
      (setq enn (entsel "\nChoose walk-through polyline: "))
      (if (and enn
      			(OR
               		(= (cdr (assoc 0 (entget (car enn)))) "POLYLINE")
               		(= (cdr (assoc 0 (entget (car enn)))) "LWPOLYLINE")
               	)
               (< (cdr (assoc 70 (entget (car enn)))) 8)
          )
         (if (null (assoc 210 (entget (car enn))))
            (if (ucsp (trans '(0 0 1) (car enn) 0 T))
               (setq prcd nil)
               (princ "\n2D polyline must be ucs-parallel!\n")
            )
            (if (ucsp (cdr (assoc 210 (entget (car enn)))))
               (setq prcd nil)
               (princ "\n2D polyline must be ucs-parallel!\n")
            )
         )
         (princ "\nMust be a 2d polyline!\n")
      )
   )
   (setq ep nil)
   (initget (+ 1 16))
   (setq laxy (getpoint "\nLook-at point <.xy of>: "))
   (setq zval (getreal "\nElevation <need z>: "))
   (setq laxy (list (car laxy) (cadr laxy) zval))
   (setvar "BLIPMODE" 0)

;; Place the temporary divide information on layer "$$DOTS"
   (setq slayer (getvar "CLAYER"))
   (command "LAYER" "MAKE" "$$DOTS" "")
   (command "point" '(0 0))
   (setq fnum (1+ @np))
   (setq ss (entlast))
   (divpl enn fnum)
   (entdel (car enn))
   (setq ent_flag T)
   (setq pernt 1)
   (setq tangle 0.0)
   (while (< pernt fnum)
      (setq en (setq ss (entnext ss)))
      (setq pelev (+ @iz (* (- @fz @iz)
                  (/ (- pernt 1.0) (- fnum 2.0)))))
      (if (= 0 (getvar "WORLDUCS"))
         (setq tde (trans (cdr (assoc 10 (entget en))) 0 1))
         (setq tde (cdr (assoc 10 (entget en))))
      )
      (setq aitem (doso1
         (list (car tde) (cadr tde) pelev)
         (setq tcn (strcat @baname (itoa pernt)))
      ))
      (setq sld_list (append sld_list (list aitem)))
      (setq pernt (1+ pernt))
   )
   (command "erase" (ssget "X" '((8 . "$$DOTS"))) "")
   (setq scf (open (strcat @baname ".scr") "w"))
   (doso2 sld_list @dtime)
   (close scf)
   (initget "Y N  ")
   (setq input (getkword "\nDo you want to run animation ? <Y>/N : "))
   (if (not input) (setq input "Y"))
   (if (= input "Y")
      (command "script" (strcat @baname ".scr"))
   )
   (if ent_flag (entdel (car enn)))
)

;; String alignning
   (defun stra (str / z)
      (setq z (strlen str))
      (setq z (- 10 z))
      (repeat z (setq str (strcat str " ")))
      str
   )

;; DOSO --
   (defun doso1 (xyz name / a x y z str)
      (setq str name)
      (setq str (stra str))
      (setq x (rtos (car xyz) 2 0))
      (setq x (stra x))
      (setq y (rtos (cadr xyz) 2 0))
      (setq y (stra y))
      (setq z (rtos (caddr xyz) 2 0))
      (setq z (stra z))
      (setq str (strcat str x y z))
      str
   )

   (defun doso2 (sld_list @dtime / name x y z l no xyz temp n)
      (setq n 0)
      (setq l (nth n sld_list))
      (while l
         (setq name (substr l 1 10))
         (setq x (atof (substr l 11 10)))
         (setq y (atof (substr l 21 10)))
         (setq z (atof (substr l 31 10)))
         (setq xyz (list x y z))
         (prompt (strcat "\nMaking slide " name ))
         (setq no 0)
         (while (= (substr name (- 10 no) 1) " ")
            (setq name (substr name 1 (- 9 no)))
            (setq no (1+ no))
         )
         (setq dist (distance xyz laxy))
         (command "dview" ""
                  "po" (setq z laxy) (setq z xyz)
                  "d" (setq z dist)
                  "z" (setq z @lense)
                  ""
         )
         (cond
            ((= @dspt "hi") (command "hide"))
            ((= @dspt "sd") (command "shade"))
         )
         (command "mslide" name)
         (setq temp (strcat "vslide " name " delay " (itoa @dtime) "000"))
         (write-line temp scf)
         (command "view" "s" name)
         (setq l (nth (setq n (1+ n)) sld_list))
      )
   )

;; GETZ  --  Obtain elevation defaulting to current elevation
   (defun getz (s / z)
      (setq z (getreal (strcat s " Elevation <"
            (rtos (getvar "elevation")) ">: ")))
      (if (null z)
         (setq z (getvar "elevation"))
      )
      z
   )

; DIVPL  --  Divide polyline into n animation steps.  One step is placed
;            at the start and one at the end of the polyline, and n - 2
;            in the middle. For historical reasons, DIVPL is called with
;            1 one greater than the number of points desired.
   (defun divpl (p n / enn op tda tdb)
      (if (setq op (= 0 (logand 1 (cdr (assoc 70 (entget (car p)))))))
         (progn
            (setq tda
              (trans (cdr (assoc 10 (entget (entnext (car p))))) (car p) 1)
            )
            (command "point" (list (car tda) (cadr tda)))
         )
      )
      (command "divide" p (- n (if op 2 1)))
      (if op
         (progn
            (setq enn (car p))
            (while (/= "SEQEND" (cdr (assoc 0 (entget (entnext enn)))))
               (setq enn (entnext enn))
            )
            (setq tdb (trans (cdr (assoc 10 (entget enn))) enn 1))
            (command "point" (list (car tdb) (cadr tdb)))
         )
      )
   )

;       UCSP -- Check for UCS-parallel entities
;               Input is extrusion vector.
;               Returns T if UCS-parallel, nil if not.
   (defun ucsp (edir / udir arbval dx dy dz)
      (setq udir   (trans '(0 0 1) 1 0 t)
            dx     (- (car edir) (car udir))
            dy     (- (cadr edir) (cadr udir))
            dz     (- (caddr edir) (caddr udir))
            arbval (/ 1.0 64.0)
      )
      (if (< (+ (* dx dx) (* dy dy) (* dz dz)) 1E-20)
         (equal (and (< (abs (car edir)) arbval) (< (abs (cadr edir))))
                (and (< (abs (car udir)) arbval) (< (abs (cadr udir))))
         )
         nil
      )
   )

;;-------------------------------------------------------------------------;;
;; Script file run

(defun c:3d_scr ( / sl scr_name)
   (cadpl)
   (lisp_init)
   (print ">> Script Run")
   (if @baname
      (setq scr_name @baname)
      (progn
         (setq sl (strlen (getvar "dwgprefix")))
         (setq scr_name (substr (getvar "dwgname") (1+ sl)))
      )
   )
   (setq scr_name (getfiled "Select script file" scr_name "scr" 8))
   (command "script" scr_name)
   (lisp_reco)
   (princ)
)

;;-------------------------------------------------------------------------;;
;; Walking line draw

(defun c:3d_path ( / pts pt1 pt pt_list pw)
   (cadpl)
   (lisp_init)
   (print ">> Walking Line Draw")
   (setq pw (getvar "plinewid"))
   (graphscr)
   (setq pt1 (getpoint "\nFirst walking path point: "))
   (setq pts pt1)
   (setvar "orthomode" 0)
   (while pt1
      (setq pt (getpoint pt1 "\nNext walking path point: "))
      (if pt
         (progn
            (grdraw pt1 pt 7)
            (setq pt_list (append pt_list (list pt)))
            (setq pt1 pt)
         )
         (setq pt1 nil)
      )
   )
   (if pt_list
      (progn
         (redraw)
         (command "pline" pts)
         (foreach n pt_list (command n))
         (command "c")
         (command "pedit" "l" "s" "")
      )
   )
   (lisp_reco)
   (setvar "plinewid" pw)
   (princ)
)
