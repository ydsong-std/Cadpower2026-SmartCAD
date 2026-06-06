;;;;;


(defun c:WINDOW_SYMBOL_TEXT ()
  (cadpl)
  (print ">> Window Symbol Text")
  (lisp_init)
  (setvar "cmdecho" 0)
  (if (not wst_lay)
     (setq wst_lay (setlayer "C17"))
  )
  (if (not wst_slay)
     (setq wst_slay (setlayer "C20"))
  )
;; Leader draw main function.
   (defun dlea_main ()
      (setq _pm_ 1 k_wd_del nil)
      (setq cu_scl (getvar "ltscale"))
      (setq dcl_id (load_dialog "wd_sym.dcl"))
      (if (< dcl_id 0) (exit))
      (setq wh_next 5)
      (while (> wh_next 0)
         (if (not (new_dialog "symb" dcl_id))
            (exit)
         )
         (sld_image "sym_img" "cadp4(wd_sym)")
         (slist_dfs)             ; Read wd_sym.dat
         (sym_default)               ; Display the last list
         (set_tile "wst_lay_txt" wst_lay)
         (set_tile "wst_slay_txt" wst_slay)
         (action_tile "sym_list"   "(setq focus $value)(setting focus)")
         (action_tile "st_list" "(setq pop $value)(set_ts pop)")
         (action_tile "txt"  "(setq wst_txt (strcase $value))")
         (action_tile "t_height"  "(setq t_hgt  (atof $value))")
         (action_tile "sym_size"  "(setq s_size (atof $value))")
         (action_tile "add" "(add_item)")
         (action_tile "del" "(setq sym_list(del_list sym_list focus))")
         (action_tile "_pm" "(pm_edit)")	;(setq _pm_ (atoi $value))
         (action_tile "plus" "(setq _pm_ (1+ _pm_))(set_tile \"_pm\"  (itoa _pm_))")
         (action_tile "minus" "(minus_fun)")
         (action_tile "wst_layer" "(wst_fun_lay)")
         (action_tile "wst_slayer" "(wst_fun_slay)")
         (setq wh_next (start_dialog))
         (if (= wh_next 1)(draw_sym))
      ) ; end while
   ) ; end form_main ()
;;-----------------------------------------------------------
(defun minus_fun ()
	(setq _pm_ (1- _pm_))
	(if (< _pm_ 0) (setq _pm_ 0))
	(set_tile "_pm" (itoa _pm_))
)
(defun pm_edit ()
    (setq cnt 1 wst_flag 1)
	(repeat (strlen $value)
		(setq sub_str (substr $value cnt 1))
        (setq asc_code (ascii sub_str))
        (if (and (> asc_code 47)(< asc_code 58)) 
		    (setq wst_flag 1)
			(progn
				(setq wst_flag 0)
				(alert "This data is no number.")
				(done_dialog 0)
				(null)
			)
		)
		(setq cnt (+ cnt 1))	
	)
	(if (= wst_flag 1) (setq _pm_ (atoi $value)) (progn (alert "This data is no number.") (done_dialog 0)) )	
)
(defun wst_fun_lay ()
   (setq wst_lay (car (get_layer "LAYER" wst_lay "S")))
   (set_tile "wst_lay_txt" wst_lay)
)
(defun wst_fun_slay ()
   (setq wst_slay(car (get_layer "LAYER" wst_slay "S")))
   (set_tile "wst_slay_txt" wst_slay)
)
;;-----------------------------------------------------------

   ;; Read dlea.dat for default list.
   (defun slist_dfs (/ fd);( / fd file r_line name n item tx_item th_item)
      (setq sym_list nil)
      (setq file (findfile(strcat cadp_path "\\wd_sym.dat")))
      (if file
         (progn
            (setq fd (open file "r"))
            (while (setq r_line (read-line fd))
               (setq name (strcase r_line))
               (if (not (member name sym_list))
                  (setq sym_list (cons name sym_list))
               )
            )
            (setq fd (close fd))
            (if (and sym_list (>= (getvar "maxsort") (length sym_list)))
               (setq sym_list (acad_strlsort sym_list))
            )
            (if sym_list
               (progn
                  (setq sym_list (acad_strlsort sym_list))
                  (cadp_box "sym_list" sym_list)
               )
            )
         ) ; end progn
      ) ; end if
   ) ; end dlist_dfs ()

   ;;----------------------------------------------------------------------;;
   ;; For the first time, display the last list
   (defun sym_default ( / focus)
      (if sym_list
         (progn
            (if wst_txt
               (progn
                  (set_tile "txt" wst_txt)
                  (setq focus (itoa (wh_focus wst_txt sym_list)))
                  (set_tile "sym_list" focus)
               )
               (progn
                  (set_tile "txt"  (setq wst_txt  (car sym_list)))
                  (set_tile "sym_list" "0")
               )
            ) ; end if - d_name
         ) ; end progn
      ) ; end if - sym_list
      (if t_hgt
         (set_tile "t_height" (rtos t_hgt 2 1))
         (set_tile "t_height" (rtos (setq t_hgt 3) 2 1))
      )
      (if s_size
         (set_tile "sym_size" (rtos s_size 2 1))
         (set_tile "sym_size" (rtos (setq s_size 12) 2 1))
      )
      (set_tile "_pm" (itoa _pm_))
      (setq st_list (set_tstyle))
      (start_list "st_list")
      (mapcar 'add_list st_list)
      (end_list)
      (if (and ts (member ts st_list))
         (progn
            (setq pop (wh_focus ts st_list))
            (set_tile "st_list" (itoa pop))
         )
         (progn
            (setq ts (car st_list))
            (set_tile "st_list" "0")
         )
      )
   ) ; end default ()

   ;;----------------------------------------------------------------------;;
   ;; When list_box is active, set_tile "type", "length", "width".
   (defun setting (focus / numth)
      (setq numth (read focus))
      (setq wst_txt  (nth numth sym_list))
      (set_tile "txt" wst_txt)
   ) ; end setting ()

   ;;----------------------------------------------------------------------;;
   ;;
   (defun set_tstyle ()
      (setq cts (tblnext "style" T))
      (setq st_list (list (cdr (assoc 2 cts))))
      (while cts
         (setq cts (tblnext "style"))
         (setq cts (cdr (assoc 2 cts)))
         (if cts
            (setq st_list (append st_list (list cts)))
         )
      ) ; end while
      st_list
   ) ; end set_tstyle ()

   ;;----------------------------------------------------------------------;;
   ;;
   (defun set_ts (pop1 / )
      (setq ts (nth (atoi pop1) st_list))
      (set_tile "st_list" pop1)
   ) ; end set_ts ()

   ;;----------------------------------------------------------------------;;
   ;; Save the current list to file.  Null lists are allowed.
   (defun save_list (list3 / fd)
      (setq fd (open (strcat cadp_path "\\wd_sym.dat") "w"))
      (if list3 (foreach n list3 (write-line n fd)))
      (setq fd (close fd))
   ) ; end save_list ()

   ;;----------------------------------------------------------------------;;
   ;; Focus to list box with selected item.
   (defun wh_focus (item2 the_list / item3 focus)
      (setq focus (- (length the_list)
                     (length (member item2 the_list)))
      )
      focus
   ) ; end focus ()

   ;;----------------------------------------------------------------------;;
   ;; Add to list_box with new item.
   (defun add_item ()
	  (if (/= (strlen wst_txt) 0)
	  (progn
      (if (chk_string ts)
        (progn
           (setq k_wd_memb (member wst_txt sym_list))
           (if k_wd_memb
              (alert "Text is already exist...")
              (progn
                 (setq sym_list (append sym_list (list wst_txt)))
                 (save_list sym_list)
                 (setq sym_list (acad_strlsort sym_list))
                 (cadp_box "sym_list" sym_list)
              )
           )
        )
      )
	  )
	  (alert "Symbol text is empty.")
	  )
   ) ; end add_item ()

   ;;----------------------------------------------------------------------;;
   ;; Delete list selected item from current list box
   (defun del_list (k_sym_list k_focus); / num numth del_item)
      (setq num 0 numth (read k_focus)u_list nil)
      (setq del_item (nth numth k_sym_list))
      (while (< num (length k_sym_list))
         (setq item (nth num k_sym_list))
         (if (/= del_item item)
            (setq u_list (append u_list (list item)))
         )
         (setq num (1+ num))
      ) ; end while
      (save_list u_list)
      (cadp_box "sym_list" u_list)           ; Display new list to current list box
      (if (= u_list nil)
         (alert "Deleted All Text")
      )
      u_list
   ) ; end del_list ()

   ;;----------------------------------------------------------------------;;
   ;; Check text style name.
   (defun chk_string (str / flag)
      (setq flag nil)
      (if (wcmatch str "*[]`#`@`.`?`*`~`[`,`'!%^&()+={}|`\\:;\"<>/]*")
         (progn
           (alert "특수 문자는 입력할 수 없습니다.")  ; Invaild string
           (setq flag nil)
         )
         (setq flag T)
      ) ; end if - invalid string
      flag
   ) ; end chk_string()

   ;;----------------------------------------------------------------------;;
   ;; draw leader line and write text.
   (defun draw_sym ()
     (setq txt_size (* cu_scl t_hgt))
     (setq sym_size (/ (* cu_scl s_size) 2))
     (while
        (setq sym_pt (getpoint "\n기호 위치: "))
        (setvar "blipmode" 0)
        (make_clayer wst_slay)
        (command "circle" sym_pt sym_size)
        (command "line" (polar sym_pt (dtr 180) sym_size)
                        (polar sym_pt 0 sym_size) "")
        (make_clayer wst_lay)
        (command "text" "m" (polar sym_pt (dtr 270)(* sym_size 0.5)) txt_size "0" wst_txt)
        (command "text" "m" (polar sym_pt (dtr 90)(* sym_size 0.5))  txt_size "0" (itoa _pm_))
        (setvar "blipmode" 1)
     )
  )

   ;;----------------------------------------------------------------------;;

   (dlea_main)
   (unload_dialog dcl_id)
   (lisp_reco)
   (princ)
) ; end c:dlea ()

;;-------------------------------------------------------------------------;;
