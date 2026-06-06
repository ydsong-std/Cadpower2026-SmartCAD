;;-------------------------------------------------------------------------;;
;; In paper space, display one of the used layer in current drawing.
;; 1993. 12. 8. => 12. 10.

(defun c:LAYERCHECKCHANGE ( / dcl_id)
   (defun ladi_main ( / lay_item lay_name inp com)
      (setq lf_list '() lat_list '())
      (setq lay_item (tblnext "LAYER" T))
      (setq lay_name (cdr (assoc 2 lay_item)))
      (setq ladi_list (list lay_name))
      (setq com (cdr (assoc 70 lay_item)))
      (if (= com 64)
         (setq lat_list (append lat_list (list lay_name)))
         (if (= com 65)
            (setq lf_list (append lf_list (list lay_name)))
         )
      )
      (while lay_item
         (setq lay_item (tblnext "LAYER"))
         (if lay_item
            (progn
               (setq lay_name (cdr (assoc 2 lay_item)))
               (if (ssget "x" (list (cons 8 lay_name)))
                  (setq ladi_list (append ladi_list (list lay_name)))
               )
               (setq com (cdr (assoc 70 lay_item)))
               (if (= com 64)
                  (setq lat_list (append lat_list (list lay_name)))
                  (if (= com 65)
                     (setq lf_list (append lf_list (list lay_name)))
                  )
               )
            ) ; end progn
         ) ; end if
      ) ; end while
      (initget "A S  ")
      (setq inp (getkword "\n>> All layer display/<Select layer display>?"))
      (if (not inp) (setq inp "S"))
      (if (= (strcase inp) "A")
         (ladi_all ladi_list)
         (ladi_sel ladi_list lf_list lat_list)
      )
   ) ; end ladi_main ()
   ;;-------------------------------------------------------------------------;;

   (cadpl)
   (print ">>Layer Check Change")
   (lisp_init)
   (setq old_err *error*
         *error* ladi_err)
   (setvar "cmdecho" 0)
   (setq cu_ola (getvar "clayer"))
   (setq tmode (getvar "tilemode"))
   (setq maxvp (getvar "maxactvp"))
   (setq uicon (getvar "ucsicon"))
   (setvar "blipmode" 0)
   (setvar "ucsicon" 0)
   (ladi_main)
   (setq *error* old_err)
   (setvar "cmdecho" 1)
   (SETVAR "BLIPMODE" 1)
   (setvar "tilemode" tmode)
   (setvar "maxactvp" maxvp)
   (setvar "ucsicon" uicon)
   (lisp_reco)
   (princ)
) ; end c:ladi ()

(defun ladi_sel (ladi_list lf_list lat_list / dcl_id ladi_next layer_name focus
                                             self ss ch_name n elist)
   (setq dcl_id (load_dialog "layer.dcl"))
   (if (< dcl_id 0) (exit))
   (setq ladi_next 5)
   (while (> ladi_next 0)
      (if (not (new_dialog "slayer" dcl_id)) (exit))
      (start_list "layer_lst")
      (mapcar 'add_list ladi_list)        ; initialize list box
      (end_list)
      (if layer_name
         (progn
            (set_tile "layer_name" layer_name)
            (setq focus (itoa (wh_focus layer_name ladi_list)))
            (set_tile "layer_lst" focus)
         )
         (progn
            (setq layer_name (car ladi_list))
            (set_tile "layer_name" layer_name)
            (set_tile "layer_lst" "0")
         )
      ) ; end if
      (mode_tile "layer_name" 2)
      (action_tile "layer_lst" "(setq self $value)(setq layer_name (ladi_set self))")
      (action_tile "layer_name" "(setq layer_name (strcase $value))")
      (setq ladi_next (start_dialog))
      (if (= ladi_next 1)
         (if (member layer_name ladi_list)
            (progn
               (command "layer" "t" "*" "s" layer_name "f" "*" "")
               ;; Layer change loop.
               (setq ss T)
               (while ss
                  (princ (msgtable 750;|"\n>> Select object to layer change..."|;))
                  (setq ss (ssget))
                  (if ss
                     (progn
                        (setq ch_name (car (get_layer "LAYER" layer_name "S")))
                        (if (= wh_next 1)
                           (if ch_name
                              (progn
                                 (setq n 0)
                                 (repeat (sslength ss)
                                    (setq elist (entget (ssname ss n)))
                                    (setq elist (subst (cons 8 ch_name)
                                                (assoc 8 elist) elist))
                                    (entmod elist)
                                    (setq n (1+ n))
                                 ) ; end repeat
                                 (if (not (member ch_name ladi_list))
                                    (setq ladi_list
                                       (append ladi_list (list ch_name)))
                                 )
                              )
                           ) ; end if - ch_name
                        )
                     ) ; end progn - ss
                  ) ; end if - ss
               ) ; end while - ss
               (setq focus (1+ (wh_focus layer_name ladi_list)))
               (if (< focus (length ladi_list))
                  (setq layer_name (nth focus ladi_list))
                  (setq layer_name nil)
               )
            ) ; end progn
            (alert (strcat(msgtable 275;| "Cannot find layer "|;) layer_name "."))
         ) ; end if
         (progn
            (if lf_list
               (progn
                  (command "layer")
                  (foreach n lat_list (command "t" n))
                  (foreach n lf_list (command "f" n))
                  (command "s" cu_ola "")
               )
               (command "layer" "t" "*" "s" cu_ola "")
            )
         )
      ) ; end if
   ) ; end while
) ; end ladi_sel ()

   (defun ladi_set (self / layer_name)
      (setq layer_name (nth (read self) ladi_list))
      (set_tile "layer_name" layer_name)
      layer_name
   ) ; end ladi_set
(defun ladi_all (ladi_list / ladi_list lay_num col row ssize_x ssize_y vcenter
                            vsize_x vsize_y low_lef up_righ vp_cen col_dist
                            row_dist n dist ll ur lay text_hg pt1 text_pt
                            tstyle pnt string ss temp low up ssl ss_list
                            sslay elist str ny)
   (if (>= (getvar "maxsort") (length ladi_list))
      (setq ladi_list (acad_strlsort ladi_list))
   )
   (setq lay_num (length ladi_list))
   (cond
      ((< lay_num 7) (setq col 3 row 2))
      ((and (> lay_num 6)  (< lay_num 13)) (setq col 4 row 3))
      ((and (> lay_num 12) (< lay_num 21)) (setq col 5 row 4))
      ((and (> lay_num 20) (< lay_num 31)) (setq col 6 row 5))
      ((> lay_num 30) (setq col nil row nil))
   ) ; end cond
   (setvar "maxactvp" (1+ (* col row)))
   (if (and col row)
      (progn
         (setvar "tilemode" 0)
         (setvar "ucsicon" 0)
         (command "pspace")
         (if (> (sslength (ssget "x")) 2)
            (progn
               (princ (msgtable 333;|"\n>> Drawing entities already exist in the paper space."|;))
               (initget "No Yes  ")
               (setq ny (getkword (msgtable 328;|"\n>> Do you want to erase it ? <Y>es/No : "|;)))
               (if (not ny) (setq ny "Yes"))
               (if (= ny "Yes")
                  (command "erase" "all" "")
               )
            )
         )
;; Change paper space, decide to viewports size by current screen size.
         (setq ssize_x (car  (getvar "screensize"))) ; screen x resolution
         (setq ssize_y (cadr (getvar "screensize"))) ; screen y resolution
         (setq vcenter (getvar "viewctr"))           ; cur_view center pnt
         (setq vsize_y (getvar "viewsize"))          ; current view x size
         (setq vsize_x (/ (* ssize_x vsize_y) ssize_y)) ; current view y size
         (setq low_lef (polar (polar vcenter (dtr 180) (/ vsize_x 2))
                              (dtr 270) (/ vsize_y 2)))
         (setq up_righ (polar (polar low_lef (dtr 0) (* (/ vsize_x col) 0.9))
                              (dtr 90) (* (/ vsize_y row) 0.75)))
         (setq vp_cen (polar low_lef (angle low_lef up_righ)
                                     (/ (distance low_lef up_righ) 2)))
         (setq col_dist (/ vsize_x col))
         (setq row_dist (/ vsize_y row))

;;;;; Make viewports and layer display routine.
         (setq n 0 dist 0.0)
         (repeat col
            (setq ll (polar low_lef (dtr 0) dist))
            (setq ur (polar up_righ (dtr 0) dist))
            (repeat row
               (setq lay (nth n ladi_list))
               (if lay
                  (progn
                     (command "mview" ll ur)
                     (command "mspace")
                     (command "vplayer" "f" "*" "" "t" lay "" "")
                     (setq ll (polar ll (dtr 90) row_dist))
                     (setq ur (polar ur (dtr 90) row_dist))
                  )
               )
               (setq n (1+ n))
            ) ; end repeat - row
            (setq dist (+ dist col_dist))
         ) ; end repeat - col
         (command "pspace")

;;;;; Write layer name routine - text style is romans.
         (setq text_hg (* (/ vsize_x col) 0.0625))
         (setq pt1 (polar up_righ (dtr 180) (* (/ vsize_x col) 0.45)))
         (setq text_pt (polar pt1 (dtr 90) text_hg))
         (setq tstyle (getvar "textstyle"))
         (command "style" "romans" "romans" "" "" "" "" "" "")
         (setq n 0)
         (repeat col
            (setq pnt text_pt)
            (repeat row
               (setq string (nth n ladi_list))
               (if string
                  (progn
                     (command "text" "j" "m" pnt text_hg "" string)
                     (setq pnt (polar pnt (dtr 90) row_dist))
                  )
               )
               (setq n (1+ n))
            ) ; end repeat - row
            (setq text_pt (polar text_pt (dtr 0) col_dist))
         ) ; end repeat - col
         (command "zoom" "e")
         (command "mspace")
         (setvar "textstyle" tstyle)

;;;;; Layer change command.
         (setq ss T)
         (while ss
            (princ (msgtable 750;|"\n>> Select object to layer change..."|;))
            (setq ss (ssget))
            (if ss
               (progn
                  (princ (msgtable 720;|"\n>> Select layer viewport by double-click..."|;))
                  (setq temp (getpoint))
                  (setq ssize_x (car  (getvar "screensize")))
                  (setq ssize_y (cadr (getvar "screensize")))
                  (setq vcenter (getvar "viewctr"))
                  (setq vsize_y (getvar "viewsize"))
                  (setq vsize_x (/ (* ssize_x vsize_y) ssize_y))
                  (setq low (polar (polar vcenter (dtr 180) (/ vsize_x 2))
                                                  (dtr 270) (/ vsize_y 2)))
                  (setq up  (polar (polar vcenter (dtr 0)  (/ vsize_x 2))
                                                  (dtr 90) (/ vsize_y 2)))
                  (setq ssl (ssget "w" low up))
                  (if ssl
                     (setq ss_list (entget (ssname ssl 0))
                           sslay   (cdr (assoc 8 ss_list)))
                     (setq sslay "0")
                  )
                  (setq n 0)
                  (repeat (sslength ss)
                     (setq elist (entget (ssname ss n)))
                     (setq elist (subst (cons 8 sslay) (assoc 8 elist) elist))
                     (entmod elist)
                     (setq n (1+ n))
                  ) ; end repeat
               ) ; end progn
            ) ; end if - ss
         ) ; end while
      ) ; end progn
   ) ; end if - col / row
) ; end ladi_all

   (defun ladi_set (self / layer_name)
      (setq layer_name (nth (read self) ladi_list))
      (set_tile "layer_name" layer_name)
      layer_name
   ) ; end ladi_set

;;-------------------------------------------------------------------------;;
