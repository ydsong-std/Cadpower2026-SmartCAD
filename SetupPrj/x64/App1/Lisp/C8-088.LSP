;;-------------------------------------------------------------------------;;
;; Color on / off.
;; 1994. 3. 3.

;; Color off.
(defun c:COLOR_SELECT_OFF ( / escflag)
   (cadpl)
   (print ">> Color Select Off")
   (lisp_init)
   (setvar "cmdecho" 0)
   (setq escflag nil)
   (csf_main escflag)
   ;(lisp_reco)
   (princ)
) ; end c:clof ()

;; Color except off.
(defun c:COLOR_EXCEPT_OFF ( / escflag)
   (cadpl)
   (print ">> Color Except Off")
   (lisp_init)
   (setvar "cmdecho" 0)
   (setq escflag T)
   (csf_main escflag)
   ;(lisp_reco)
   (princ)
) ; end c:clof ()

(defun csf_main (escflag / clon_list sel_list n new_list mth css
                           item del_col_name applist tt)
   (princ "\n...선택 대화상자[Enter/Space]...")
   (get_col_list)
   (setq clon_list get_clist get_clist nil)
   (setq ess (ssget))
   (if ess
      (progn
         (setq n 0)
         (repeat (sslength ess)
            (setq ename (ssname ess n))
            (setq ecol (assoc 62 (entget ename)))
            (if ecol
               (setq ecol (col_numtostr (cdr ecol)))
               (progn
                  (setq col_lay (cdr (assoc 8 (entget ename))))
                  (setq ecol (col_numtostr (cdr (assoc 62
                                           (tblsearch "layer" col_lay)))))
               )
            )
            (if (not (member ecol sel_list))
               (setq sel_list (cons ecol sel_list))
            )
            (setq n (1+ n))
        ) ; end repeat
      )
      (if (and clon_list (> (length clon_list) 0))
         (progn
            (get_dcl nil "mcolor" nil "cl_list" "cl_name" clon_list)
            (setq sel_list sel_item sel_item nil)
            (if (/= wh_next 1) (setq sel_list nil))
         )
         (alert "Cannot find apply list.")
      )
   ) ; end if - ess
   (if sel_list
      (if escflag
         (progn
            (setq n 0 applist '())
            (repeat (length clon_list)
               (setq tt (nth n clon_list))
               (if (not (member tt sel_list))
                  (setq applist (append applist (list tt)))
               )
               (setq n (1+ n))
            )
            (setq sel_list applist)
         )
      )
   )
   (if sel_list
      (color_ss sel_list)
   )
   (princ)
) ; end csf_main ()
;;-------------------------------------------------------------------------;;
;; Color on.
(defun c:COLOR_SELECT_ON ( / clof_num_list sel_list n new_list mth css ename_list item)
   (cadpl)
   (print ">> Color Select On")
   (lisp_init)
   (setvar "cmdecho" 0)

   (if (not clof_list)
      (c:lon)
      (progn
         (get_dcl nil "mcolor" nil "cl_list" "cl_name" clof_list)
         (setq sel_list sel_item sel_item nil)
         (if (/= wh_next 1) (setq sel_list nil))
         (setq n 0 clof_num_list '())
         (repeat (length clof_list)
            (setq mth (nth n clof_list))
            (setq clof_num_list (append clof_num_list 
                                        (list (atoi(col_strtonum mth)))))
            (setq n (1+ n))
         )
         (setq n 0)
         (if sel_list
            (repeat (length sel_list)
               (setq app_col (atoi (col_strtonum (nth n sel_list))))
               (setq app_num (wh_focus (col_numtostr app_col) clof_list))
               (setq app_ss (cdr (nth app_num ss_list)))
               (setq h 0)
               (if app_ss
                  (repeat (sslength app_ss)
                     (entdel (ssname app_ss h))
                     (setq h (1+ h))
                  )
               )
               (upd_clof_list app_num)
               (setq n (1+ n))
            ) ; end repeat
         ) ; end if - sel_list
      ) ; end progn
      ;(alert "Cannot find apply list.")
   ) ; end if - clof_list
   ;(lisp_reco)
   (princ)
) ; end c:clon ()
   ;;----------------------------------------------------------------------;;
   ;; Get selection set by select color list.
   (defun color_ss (sel_list / n ss lss wh_num item tss m temp lst
                               ename comp la k l)
      (setq n 0)
      (if (not clof_list) (setq clof_list '()))
      (if (not ss_list) (setq ss_list '()))
      (repeat (length sel_list)
         (setq item (nth n sel_list))
         (setq item_num (atoi (col_strtonum item)))
         (if (member item clof_list)
            (progn
               (setq wh_num (wh_focus item clof_list))
               (setq ss (cdr (nth wh_num ss_list)))
;               (setq ss (ssadd ename ss))
            )
            (setq ss (ssadd))
         )
         (setq tss (ssget "x" (list (cons 62 item_num))))
         (if tss
            (progn
               (setq m 0)
               (repeat (sslength tss)
                  (setq ename (ssname tss m))
                  (setq ss (ssadd ename ss))
                  (entdel ename)
                  (setq m (1+ m))
               )
            )
         )
         (setq temp (tblnext "layer" T))
         (if (= (cdr (assoc 62 temp)) item_num)
            (setq lst (list (cdr (assoc 2 temp))))
            (setq lst '())
         )
         (while temp
            (setq temp (tblnext "layer"))
            (if (= (cdr (assoc 62 temp)) item_num)
               (setq lst (append lst (list (cdr (assoc 2 temp)))))
            )
         )
         (if (> (length lst) 0)
            (progn
               (setq k 0)
               (repeat (length lst)
                  (setq la (nth k lst))
                  (setq lss (ssget "x" (list (cons -4 "<AND")
                            (cons 8 la) (cons 62 256) (cons -4 "AND>"))))
                  (if lss
                     (progn
                        (setq l 0)
                        (repeat (sslength lss)
                           (setq ename (ssname lss l))
                           (setq ss (ssadd ename ss))
                           (entdel ename)
                           (setq l (1+ l))
                        )
                     )
                  )
                  (setq k (1+ k))
               ) ; end repeat
            )
         ) ; end if - lst
         (if ss
            (progn
               (setq ss_list (append ss_list (list (cons item ss))))
               (if (not (member item clof_list))
                  (setq clof_list (append clof_list (list item)))
               )
            )
         )
         (setq ss nil)
         (setq n (1+ n))
      ) ; end repeat
   ) ; end color_ss ()
   ;;----------------------------------------------------------------------;;
   ;; Update color off list.
   (defun upd_clof_list (app_num / n new_clof new_ss next_num app_num)
      (if (> (length clof_list) 1)
         (if (> app_num 0)
            (progn
               (setq n 0 new_clof '() new_ss '())
               (repeat app_num
                  (setq new_clof (append new_clof (list (nth n clof_list))))
                  (setq new_ss   (append new_ss (list (nth n ss_list))))
                  (setq n (1+ n))
               )
               (setq next_num (1+ app_num))
               (if (> (length clof_list) next_num)
                  (repeat (- (length clof_list) next_num)
                     (setq new_clof (append new_clof
                                    (list (nth next_num clof_list))))
                     (setq new_ss   (append new_ss
                                    (list (nth next_num ss_list))))
                     (setq next_num (1+ next_num))
                  )
               )
               (setq clof_list new_clof)
               (setq ss_list   new_ss)
            )
            (progn
               (setq clof_list (cdr clof_list))
               (setq ss_list   (cdr ss_list))
            )
         ) ; end if - app_num > 0
         (setq clof_list '() ss_list '())
      ) ; end if
   ) ; end upd_clof_list ()
(defun get_col_list ( / n color_list item colstr_list
                        col_ss k ename colo lay_list layr temp)
   (make_lay_list)
   (if col_list
      (progn
         (setq n 0 color_list '())
         (repeat (length col_list)
            (setq item (nth n col_list))
            (setq layr (nth n col_lay_list))
            (if (not (member item color_list))
               (if (setq temp (ssget "x" (list (cons -4 "<AND") (cons 8 layr)
                                         (cons 62 256) (cons -4 "AND>"))))
                  (if (> (sslength temp) 0)
                     (setq color_list (append color_list (list item)))
                  )
               )
            )
            (setq n (1+ n))
         )
         (setq col_ss (ssget "x" (list (cons -4 "<NOT") (cons 62 256)
                                       (cons -4 "NOT>"))))
         (if (and col_ss (> (sslength col_ss) 0))
            (progn
               (setq k 0)
               (repeat (sslength col_ss)
                  (setq ename (ssname col_ss k))
                  (setq colo  (cdr (assoc 62 (entget ename))))
                  (if (not (member colo color_list))
                     (setq color_list (append color_list (list colo)))
                  )
                  (setq k (1+ k))
               )
            )
         ) ; end if - col_ss
         (setq n 0 colstr_list '())
         (repeat (length color_list)
            (setq item (nth n color_list))
            (setq colstr_list (append colstr_list (list (col_numtostr item))))
            (setq n (1+ n))
         )
      )
   ) ; end if - col_list
   (setq get_clist colstr_list)
) ; end get_col_list ()

;;----------------------------------------------------------------------------;;
;; make current layer lists.

(defun make_lay_list ( / lay_item lay_name col_name lty_name lay_list)
   (setq lay_item (tblnext "LAYER" T))
   (setq lay_name (cdr (assoc 2 lay_item)))
   (setq col_name (cdr (assoc 62 lay_item)))
   (setq lty_name (cdr (assoc 6 lay_item)))
   (setq lay_list (list lay_name))
   (setq col_list (list col_name))
   (setq lty_list (list lty_name))
   (while lay_item
      (setq lay_item (tblnext "LAYER"))
      (if lay_item
         (progn
            (setq lay_name (cdr (assoc 2 lay_item)))
            (setq col_name (cdr (assoc 62 lay_item)))
            (setq lty_name (cdr (assoc 6 lay_item)))
            (setq lay_list (append lay_list (list lay_name)))
            (setq col_list (append col_list (list col_name)))
            (setq lty_list (append lty_list (list lty_name)))
         ) ; end progn
      ) ; end if
   ) ; end while
   (setq col_lay_list lay_list)
   (setq m_lay_list lay_list)
) ; end make_lay_list ()
(defun get_dcl (the_name dcl_type what list_key edit_key apply_list
                                   / item name loop focus the_id)
   (if apply_list
      (setq the_list apply_list)
      (if what
         (progn
            (setq item (tblnext what T))
            (setq name (cdr (assoc 2 item)))
            (setq the_list (list name))
            (while item
               (setq item (tblnext what))
               (if item
                  (progn
                     (setq name (cdr (assoc 2 item)))
                     (setq the_list (append the_list (list name)))
                  ) ; end progn
               ) ; end if    
            ) ; end while
         )
      ) ; end if - what
   ) ; end if - apply_list
   (if the_list
      (progn
         ;; Load a dialogue from dialogue file
         (setq the_id (load_dialog "layer.dcl"))
         (if (< the_id 0) (exit))
         (setq loop T)
         (while loop
            (if (not (new_dialog dcl_type the_id)) (exit))
            (start_list list_key)
            (mapcar 'add_list the_list)        ; initialize list box
            (end_list)
            (if the_name
               (progn
                  (set_tile edit_key the_name)
                  (setq focus (itoa (wh_focus the_name the_list)))
                  (setq sel_item (list the_name))
               )
               (progn
                  (set_tile edit_key (setq the_name (car the_list)))
                  (setq focus "0")
                  (setq sel_item (list the_name))
               )
            ) ; end if
            (if (= (strcase (substr dcl_type 1 1)) "S")
               (progn
                  (mode_tile edit_key 2)
                  (set_tile list_key focus)
               )
               (progn
                  (mode_tile edit_key 1)
                  (set_tile list_key focus)
               )
            )
            (action_tile list_key "(setq sel_item (act_list $value the_list edit_key dcl_type))")
            (action_tile edit_key "(setq sel_item (list (strcase $value)))")
            (setq wh_next (start_dialog))
            (if (= wh_next 1)
               (progn
                  (if sel_item (setq the_name (car sel_item)))
                  (if (member the_name the_list)
                     (setq loop nil)
                     (progn
                        (alert (strcat "Cannot find " the_name "."))
                        (setq sel_item nil the_name nil)
                     )
                  )
               )
               (setq loop nil)
            ) ; end if
         ) ; end while
         (unload_dialog the_id)
      ) ; end progn
      (alert "Cannot find apply list.")
   ) ; end if - the_list
) ; end get_dcl ()

(defun act_list (pick the_list edit_key dcl_type / sel_item the_name)
   (setq sel_item (m_slist pick the_list))
   (if (= (strcase (substr dcl_type 1 1)) "S")
      (setq the_name (sett sel_item the_list edit_key))
   )
   sel_item
)

(defun sett (sel_item the_list edit_key / the_name)
   (setq the_name (car sel_item))
   (set_tile edit_key the_name)
   the_name
) ; end sett
 (defun m_slist (self dsp_list / m_list self_list self_no n item)
   (setq m_list nil self_list nil)
   (if self
      (progn
         (while (setq self_no (read self))
            (setq self_list (cons self_no self_list))
            (setq self (substr self (+ 2 (strlen (itoa self_no)))))
         )
         (setq n 0)
         (while (< n (length dsp_list))
            (if (member n self_list)
               (progn
                  (setq item (nth n dsp_list))
                  (if (= (member item m_list) nil)
                     (setq m_list (cons item m_list))
                  )
               )
            ) ; end if
            (setq n (1+ n))
         ) ; end while
      ) ; end progn
      (setq m_list nil)
   ) ; end if
   m_list
) ; end m_slist ()

(princ)
