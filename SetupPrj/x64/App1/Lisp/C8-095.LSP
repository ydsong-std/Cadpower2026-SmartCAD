(defun C:CADASTRAL_MAP_AREA ()
  (graphscr)
  (cadpl)
  (print ">> Cadastral Map Area")
  (lisp_init)
  (setq cusc (getvar "ltscale"))
  (setvar "blipmode" 0)
  (setvar "osmode" 32)
  (if (= setscal nil) (setq setscal cusc))
  (setq inp (getint (strcat "\n축척<" (rtos setscal 2 0) ">: ")))
  (if (numberp inp) (setq setscal inp) (setq setscal cusc))

  (if (= strcode nil) (setq strcode 1))
  (setq inp (getint (strcat "\n시작 번호<" (rtos strcode 2 0) "> : ")))
  (if (numberp inp) (setq strcode inp) (setq strcode 1))
  (setq loop T)

  (setq ptlist '())
  (if (setq inp (getpoint "\n첫번째 점: ")) (setq ptlist 
  	(append ptlist (list inp))) (Loop nil))
  (if (setq inp (getpoint "\n두번째 점: ")) (setq ptlist (append ptlist (list 

inp))) (Loop nil))
  (if (setq inp (getpoint "\n세번째 점: ")) (setq ptlist (append ptlist (list 

inp))) (Loop nil))

  (while Loop
    (setq entlastcode (entlast)
	  entlastnext entlastcode)
    (setvar "osmode" 0)
    (setq d1 (distance (nth 0 ptlist) (nth 1 ptlist))
	  d2 (distance (nth 1 ptlist) (nth 2 ptlist))
	  d3 (distance (nth 2 ptlist) (nth 0 ptlist)))(terpri)

    ; angle 90' point Calculator
    (setq p1 (/ (- (+ (* d1 d1) (* d2 d2)) (* d3 d3)) (* d1 2)))
    (setq p1 (polar (nth 1 ptlist) (angle (nth 1 ptlist) (nth 0 ptlist)) p1))
    (setq p2 (/ (- (+ (* d2 d2) (* d3 d3)) (* d1 d1)) (* d2 2)))
    (setq p2 (polar (nth 2 ptlist) (angle (nth 2 ptlist) (nth 1 ptlist)) p2))
    (setq p3 (/ (- (+ (* d3 d3) (* d1 d1)) (* d2 d2)) (* d3 2)))
    (setq p3 (polar (nth 0 ptlist) (angle (nth 0 ptlist) (nth 2 ptlist)) p3))

    (setq lim1 (ssget (polar (nth 0 ptlist) (angle (nth 0 ptlist) (nth 1 ptlist)) (/ (distance (nth 0 ptlist) (nth 

1 ptlist)) 2)))
	  lim2 (ssget (polar (nth 1 ptlist) (angle (nth 1 ptlist) (nth 2 ptlist)) (/ (distance (nth 1 ptlist) (nth 

2 ptlist)) 2)))
	  lim3 (ssget (polar (nth 2 ptlist) (angle (nth 2 ptlist) (nth 0 ptlist)) (/ (distance (nth 2 ptlist) (nth 

0 ptlist)) 2))))

    (if (= lim1 nil) (command "line" (nth 0 ptlist) (nth 1 ptlist) ""))
    (if (= lim2 nil) (command "line" (nth 1 ptlist) (nth 2 ptlist) ""))
    (if (= lim3 nil) (command "line" (nth 2 ptlist) (nth 0 ptlist) ""))

   ;(command "line" p1 (nth 2 ptlist) "")
    (command "line" p2 (nth 0 ptlist) "") ;(command "line" p3 (nth 1 ptlist) "")
    ;(command "line" (nth 0 ptlist) (nth 1 ptlist) (nth 2 ptlist) "C")

    (if (< (distance p2 (nth 1 ptlist)) (distance p2 (nth 2 ptlist)))
      (progn
	(command "line" (setq tp (polar p2 (angle p2 (nth 0 ptlist)) (* setscal 4)))
			(setq tp (polar tp (angle p2 (nth 2 ptlist)) (* setscal 4)))
			(setq tp (polar tp (angle (nth 0 ptlist) p2) (* setscal 4)))
			"")
	(setq tp1 (polar (nth 0 ptlist) (angle (nth 0 ptlist) (nth 2 ptlist)) (/ (distance (nth 0 ptlist) (nth 2 

ptlist)) 2))
	      tp2 (polar (nth 0 ptlist) (angle (nth 0 ptlist)		  p2) (/ (distance (nth 0 ptlist)	      

p2) 2))
	)
	(setq tp3 (inters p2 tp1 (nth 2 ptlist) tp2))
      )
      (progn
	(command "line" (setq tp (polar p2 (angle p2 (nth 0 ptlist)) (* setscal 4)))
			(setq tp (polar tp (angle p2 (nth 1 ptlist)) (* setscal 4)))
			(setq tp (polar tp (angle (nth 0 ptlist) p2) (* setscal 4)))
			"")
	(setq tp1 (polar (nth 0 ptlist) (angle (nth 0 ptlist) (nth 1 ptlist)) (/ (distance (nth 0 ptlist) (nth 1 

ptlist)) 2))
	      tp2 (polar (nth 0 ptlist) (angle (nth 0 ptlist)		  p2) (/ (distance (nth 0 ptlist)	      

p2) 2))
	)
	(setq tp3 (inters p2 tp1 (nth 1 ptlist) tp2))
      )
    )
    (command "text" "M" tp3 (* setscal 3) "" (rtos strcode 2 0))
    (command "circle" tp3 "D" (* setscal (+ 5 (strlen (rtos strcode 2 0)))))
    (setq strcode (1+ strcode))
    (setvar "osmode" 32)
    (setq ptlist '())
    (setq lloop T)
    (while lloop
      (initget "Undo")
      (if (setq inp (getpoint "\n첫번째 점/(U)ndo: "))
	(if (= "Undo" inp)
	  (progn
	    (while entlastnext
	      (setq entlastnext (entnext entlastcode))
	      (if entlastnext (entdel entlastnext))
	      (if (< 0 strcode) (setq strcode (1- strcode)))
	    ); Entity DEL
	  )
	  (setq ptlist (append ptlist (list inp)) LLoop nil)
	)
	(setq Loop nil lloop nil)
      )
    )
    (if inp
      (progn
        (if (setq inp (getpoint "\n두번째 점: ")) (setq ptlist (append ptlist (list 

inp))) (Loop nil))
        (if (setq inp (getpoint "\n세번째 점: ")) (setq ptlist (append ptlist (list 

inp))) (Loop nil))
      )
    )
  )
  (lisp_reco)
  (princ)
)