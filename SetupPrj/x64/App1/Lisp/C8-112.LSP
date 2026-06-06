;;;;;;;
(defun C:BOX_GRID_DRAW ()
  ;;initial
  (cadpl)
  (print ">> Box Grid Draw")
  (lisp_init)
  (if (= k_gd_rnum "Space")
    (setq k_gd_rnum nil)
  )
  (setq k_temp_xnum k_gd_rnum k_temp_xspc k_gd_rspc)

  (setq k_gd_pt1 (getpoint "\n첫번째 코너: ")
        k_gd_pt3 (getcorner k_gd_pt1 "\n두번째 코너: "))
        
  (setq k_gd_pt2 (list (car k_gd_pt3) (cadr k_gd_pt1))
        k_gd_pt4 (list (car k_gd_pt1) (cadr k_gd_pt3)))

  
    
  (initget "Space")
  (setq k_gd_rnum (getint (strcat "\n간격(S)/열 갯수<--"
                  (if k_gd_rnum  (itoa k_gd_rnum) "") ">: ")))
  (if (not k_gd_rnum)
    (setq k_gd_rnum k_temp_xnum)
  );;
  (if (= k_gd_rnum "Space")
    (progn
      (setq k_gd_rspc(getdist k_gd_pt1 (strcat "\n열 간격<--"
                     (if k_gd_rspc (rtos k_gd_rspc 2 2) "") ">: ")))
      (if (not k_gd_rspc)
         (setq k_gd_rspc k_temp_xspc)
      )
      (setq k_gd_cspc (getdist k_gd_pt1 (strcat "\n행 간격<||" (rtos k_gd_rspc 2 2) ">: ")))
      (if (not k_gd_cspc)
        (setq k_gd_cspc k_gd_rspc)
      )
    );;then syntex
    (progn
      (setq k_gd_cnum (getint (strcat "\n행 갯수<||" (itoa k_gd_rnum) ">: ")))
      (if (not k_gd_cnum)
        (setq k_gd_cnum k_gd_rnum)
      )
    );;else syntex
  );;end if
  (if (not grd_key)(setq grd_key "1"))
  (setq grd_tmp_key grd_key)
  (initget "0 1")
  (setq grd_key (getkword (strcat "\n외곽선 그리기(1)/지우기(0) <" grd_key ">: ")))
  (if (not grd_key) (setq grd_key grd_tmp_key))
;;;;;
  (if (= k_gd_rnum "Space")
      (setq k_gd_rsp (/ (distance k_gd_pt1 k_gd_pt4)
             (setq k_gd_rnum(fix(/(distance k_gd_pt1 k_gd_pt4) k_gd_rspc))))
            k_gd_csp (/ (distance k_gd_pt1 k_gd_pt2)
             (setq k_gd_cnum(fix(/(distance k_gd_pt1 k_gd_pt2) k_gd_cspc)))))
      (setq k_gd_rsp (/ (distance k_gd_pt1 k_gd_pt4) k_gd_rnum)
            k_gd_csp (/ (distance k_gd_pt1 k_gd_pt2) k_gd_cnum))
  )
  (command "pline" k_gd_pt1 k_gd_pt2 k_gd_pt3 k_gd_pt4 "c")
  (command "osnap" "int,end")
  (setq hbpt1 (getpoint "\n기준점: "))
  (command "osnap" "")
  (if (/= hbpt1 nil)
    (progn
      (setq k_gd_pt0 k_gd_pt1)
      (setq hbptxl (distance k_gd_pt1 k_gd_pt2))
      (setq hbptyl (distance k_gd_pt1 k_gd_pt4))
      (setq k_gd_pt2 (list (+ (car hbpt1) hbptxl )
                           (cadr hbpt1)))
      (setq k_gd_pt3 (list (car k_gd_pt2) 
                           (+ (cadr k_gd_pt2) hbptyl )))
      (setq k_gd_pt4 (list (car hbpt1) 
                           (+ (cadr hbpt1) hbptyl )))
      (setq k_gd_pt1 hbpt1)
  ) )

  (command "erase" "l" "")
  (if (= grd_key "1")
    (command "pline" k_gd_pt1 k_gd_pt2 k_gd_pt3 k_gd_pt4 "c"))
  (command "line" k_gd_pt1 k_gd_pt2 "")
  (setq grd_delent (entlast))
  
  (command "offset" k_gd_rsp)
  (repeat (- k_gd_rnum 1) 
     (progn
        (setq grd_ent (entlast))
	(command grd_ent k_gd_pt4)  
     )
  )
  (command "")
  (command "erase" grd_delent "")

  (command "line" k_gd_pt1 k_gd_pt4 "")
  (setq grd_delent (entlast))
  
  (command "offset" k_gd_csp)
  (repeat (- k_gd_cnum 1)
     (progn
        (setq grd_ent (entlast))
	(command grd_ent k_gd_pt2)  
     )
  )
  (command "")
  (command "erase" grd_delent "")

;  (command "hatch" "gun" k_gd_rsp "0" grd_ent "")
;  (if (/= hbpt1 nil)
;    (command "move" "l" "" k_gd_pt1 k_gd_pt0))
;  (grd_explode (entlast))
;  (command "hatch" "gun" k_gd_csp "90" grd_ent "")
;  (if (/= hbpt1 nil)
;    (command "move" grd_ent "l" "" k_gd_pt1 k_gd_pt0             
;  ) )
;  (grd_explode (entlast))
;  (if (= grd_key "0")
;     (entdel grd_ent)
;  )

  (lisp_reco)
  (princ)
)
(defun C:POINT_GRID_DRAW ()
  (cadpl)
  (lisp_init)
  (setvar "osmode" 33)
  (print ">> Point Grid Draw")
  (setq k_ggd_pt1 (getpoint "\n첫번째 점: "))
  (if (= k_ggd_pt1 nil) (exit))
  
  (setq k_ggd_lst '() k_ggd_x '() k_ggd_y '()k_nt_pt k_ggd_pt1)
  (setq k_ggd_x (cons (car  k_ggd_pt1) k_ggd_x))
  (setq k_ggd_y (cons (cadr k_ggd_pt1) k_ggd_y))
  
  (setq count 1)
  (while (setq k_nt_pt (getpoint k_nt_pt "\n다음점: "))
    (setq k_ggd_lst (cons k_nt_pt k_ggd_lst))
    (setq k_ggd_x   (cons (car  k_nt_pt) k_ggd_x))
    (setq k_ggd_y   (cons (cadr k_nt_pt) k_ggd_y))
    (setq count (+ count 1))
  )

  (if (< count 3) (exit))
  
  (setvar "osmode" 0)
  (setq k_ggd_mxx (apply 'max k_ggd_x) k_ggd_mnx (apply 'min k_ggd_x))
  (setq k_ggd_mxy (apply 'max k_ggd_y) k_ggd_mny (apply 'min k_ggd_y))
  (setq k_ggd_xdst(abs(- k_ggd_mxx k_ggd_mnx)))
  (setq k_ggd_ydst(abs(- k_ggd_mxy k_ggd_mny)))

  (if (= k_ggd_rnum "Space")
    (setq k_ggd_rnum nil)
  )
  (setq k_temp_xnum k_ggd_rnum k_temp_spc k_ggd_rspc)

  ;폴리라인으로 경계선을 그린다.  
  (command "pline" k_ggd_pt1 "w" "0" "")
  (while k_ggd_lst
     (setq k_ggd_npt (car k_ggd_lst) k_ggd_lst (cdr k_ggd_lst))
     (command k_ggd_npt)
  )
  (command "c")
  ;경계선의 Entity을 받고.
  (setq k_ggd_ent (entlast)) 
  
  (initget "Space")
  (setq k_ggd_rnum (getint (strcat "\n간격(S)/열 갯수<--"
                  (if k_ggd_rnum  (itoa k_ggd_rnum) "") ">: ")))
  (if (not k_ggd_rnum)
    (setq k_ggd_rnum k_temp_xnum)
  );;
  (if (= k_ggd_rnum "Space")
    (progn
      (setq k_ggd_rspc(getdist k_ggd_pt1 (strcat "\n열 간격<--"
                     (if k_ggd_rspc (rtos k_ggd_rspc 2 2) "") ">: ")))
      (if (not k_ggd_rspc)
         (setq k_ggd_rspc k_temp_xspc)
      )
      (setq k_ggd_cspc (getdist k_ggd_pt1 (strcat "\n행 간격<||" (rtos k_ggd_rspc 2 2) ">: ")))
      (if (not k_ggd_cspc)
        (setq k_ggd_cspc k_ggd_rspc)
      )
    );;then syntex
    (progn
      (setq k_ggd_cnum (getint (strcat "\n행 갯수<||" (itoa k_ggd_rnum) ">: ")))
      (if (not k_ggd_cnum)
        (setq k_ggd_cnum k_ggd_rnum)
      )
    );;else syntex
  );;end if

;;;;;
  (if (= k_ggd_rnum "Space")
      (setq k_ggd_rsp (/ k_ggd_xdst
             (setq k_ggd_rnum(fix(/ k_ggd_xdst k_ggd_rspc))))
            k_ggd_csp (/ k_ggd_ydst
             (setq k_ggd_cnum(fix(/ k_ggd_ydst k_ggd_cspc)))))
      (setq k_ggd_rsp (/ k_ggd_ydst k_ggd_rnum)
            k_ggd_csp (/ k_ggd_xdst k_ggd_cnum))
  )

  (command "osnap" "int,end")
  (setq hbgpt1 (getpoint "\n기준점: "))
  (command "osnap" "")
  (if (/= hbgpt1 nil)
    (progn
      (setq hbgptxl (rem  (car hbgpt1)  k_ggd_csp))
      (setq hbgptyl (rem (cadr hbgpt1)  k_ggd_rsp))
      (setq k_ggd_pt0 (list (- (car  k_ggd_pt1) hbgptxl)
                            (- (cadr k_ggd_pt1) hbgptyl)
      )               )
  ) )

  (if (/= hbgpt1 nil)
    (command "move" k_ggd_ent "" k_ggd_pt1 k_ggd_pt0 ))

  (command "hatch" "gun" k_ggd_rsp "0" k_ggd_ent "")
  (if (/= hbgpt1 nil)
    (command "move" "l" "" k_ggd_pt0 k_ggd_pt1))
  (grd_explode (entlast))
  (command "hatch" "gun"  k_ggd_csp "90" k_ggd_ent "")
  (if (/= hbgpt1 nil)
    (command "move" k_ggd_ent "l" "" k_ggd_pt0 k_ggd_pt1
  ) )
  (grd_explode (entlast))
  (entdel k_ggd_ent)
  (redraw)
  (lisp_reco)
  (princ)
)
;-----------------------------------------------------------------------------|
(defun grd_explode (ent / tem_lay oce ohl e0 en e1 s0)
  (setq ohl (getvar "highlight"))       ; save value of highlight
  (setvar "highlight" 0)                ; turn highlight off
  (setq tmp_lay (cdr(assoc 8 (entget ent))))
  (command "explode" ent)  ; explode the entity
  (setq s0 (ssget "p"))
  (command "chprop" s0 "" "la" tmp_lay "c" "bylayer" "")
  (command "redraw")
  (setvar "highlight" ohl)              ; restore old highlight value
  (prin1)
)

;-----------------------------------------------------------------------------|
