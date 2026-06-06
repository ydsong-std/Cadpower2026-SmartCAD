(defun c:Overturn_COPY ( / ss pl1 pl2 pl3 pl4 en0 enli enss loop k)
 (cadpl)
 (print ">> OverTurn Copy")
 (lisp_init)
 (setvar "cmdecho" 0)
 (graphscr)
 (setq pl1 T)
 (while pl1
   (setq pl1 (getpoint "\n첫번째 코너: "))
   (if pl1
     (progn
       (initget 1)
       (setq pl2 (getcorner pl1 "\n두번째 코너: "))
       (setq ss (ssget "w" pl1 pl2))
       (if ss
	 (progn
	   (setq k 0)
	   (repeat (sslength ss)
	      (redraw (ssname ss k) 3)
	      (setq k (1+ k))
	   )
	   (setq pl3 (getpoint "\n기준점: "))
	   (if pl3
	     (progn
	       (setq pl4 (getpoint pl3 "\n위치: "))
	       (setq en0 (entlast)
		     enli '()
		     enss (ssadd)
	       )
	       (command "copy" "w" pl1 pl2 "" pl3 pl4)
	       (while (setq en0 (entnext en0))
		 (setq enli (append enli (list en0)))
	       )
	       (setq loop (setq li (length enli)))
	       (repeat loop
		 (ssadd (nth (setq li (- li 1)) enli) enss)
	       )
	       (command "copy" enss "" "@0,0,0" "@0,0,0")
	       (command "erase")
	       (foreach n enli (command n))
	       (command "")
	       (command "redraw")
	     )
	     (progn
	       (command "copy" "w" pl1 pl2 "" pl1 pl1)
	       (command "erase" "p" "")
	       (command "redraw")
	     )
	   )
	 ) ; end progn
       ) ; end if
     )
   ) ; end if - pl1
 ) ; end while
 (lisp_reco)
 (princ)
)