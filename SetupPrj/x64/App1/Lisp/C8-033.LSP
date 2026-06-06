;;-------------------------------------------------------------------------;;
;; Erase to be seleted layer.

(defun c:LAYER_ERASE ( / ss n sel_list e_lay e_ss)
   (cadpl)
   (print ">> Layer Erase")
   (lisp_init)
   (princ "\n삭제할 레이어 선택..")
   (setq ss (ssget))
   (if ss
      (progn
         (setq n 0)
         (repeat (sslength ss)
            (setq e_lay (cdr (assoc 8 (entget (ssname ss n)))))
            (if (not (member e_lay sel_list))
               (setq sel_list (cons e_lay sel_list))
            )
            (setq n (1+ n))
         )
      )
      (progn
         (setq sel_layer (get_layer "LAYER" "0" "M"))
         (setq sel_list sel_layer sel_layer nil)
      )
   )
   (if sel_list
      (progn
         (setq n 0)
         (repeat (length sel_list)
            (setq e_lay (nth n sel_list))
            (setq e_ss (ssget "x" (list (cons 8 e_lay))))
            (if e_ss
               (progn
                  (princ (strcat "\n*" e_lay "* layer is erased."))
                  (command "erase" e_ss "")
               )
            )
            (setq n (1+ n))
         )
      )
   ) ; end if - sel_list
   (lisp_reco)
   (princ)
) ; end c:el ()

;;-------------------------------------------------------------------------;;
;; Erase to be slelcted block.

(defun c:BLOCK_ERASE ( / ss sel_list n ename b_name e_ss)
  (cadpl)
  (print ">> Block Erase")
  (lisp_init)
  (princ "\n삭제할 블럭 선택..")
  (setq ss (ssget))
  (if ss
     (progn
        (setq n 0)
        (repeat (sslength ss)
           (setq ename (ssname ss n))
           (if (= (cdr (assoc 0 (entget ename))) "INSERT")
              (setq sel_list (cons (cdr (assoc 2 (entget ename))) sel_list))
           )
           (setq n (1+ n))
        )
     )
     (progn
        (get_dcl nil "mblock" "BLOCK" "bk_list" "bk_name" nil)
        (setq sel_list sel_item sel_item nil)
        (if (/= wh_next 1) (setq sel_list nil))
     )
  )
  (if sel_list
     (progn
        (setq n 0)
        (repeat (length sel_list)
           (setq b_name (nth n sel_list))
           (setq e_ss (ssget "x" (list (cons 0 "INSERT")(cons 2 b_name))))
           (if e_ss
              (progn
                 (princ (strcat "\n*" b_name "* block is erased."))
                 (command "erase" e_ss "")
              )
           )
           (setq n (1+ n))
        )
     )
  ) ; end if - sel_list
  (lisp_reco)
  (princ)
) ; end c:eb ()

;;-------------------------------------------------------------------------;;
;; Erase to be selected color.

(defun c:COLOR_ERASE ( / ss n ename ecol col_lay sel_list colstr_list new_list mth)
   (cadpl)
   (print ">> Color Erase")
   (lisp_init)
   (princ "\n삭제할 색상 선택..")
   (setq ss (ssget))
   (if ss
      (progn
         (setq n 0)
         (repeat (sslength ss)
            (setq ename (ssname ss n))
            (setq ecol (cdr (assoc 62 (entget ename))))
            (if (not ecol)
               (progn
                  (setq col_lay (cdr (assoc 8 (entget ename))))
                  (setq ecol (cdr (assoc 62 (tblsearch "layer" col_lay))))
               )
            )
            (if (not (member ecol sel_list))
               (setq sel_list (cons ecol sel_list))
            )
            (setq n (1+ n))
         ) ; end repeat
      )
      (progn
         (get_col_list)
         (setq colstr_list get_clist get_clist nil)
         (if colstr_list
           (progn
             (get_dcl nil "mcolor" nil "cl_list" "cl_name" colstr_list)
             (setq sel_list sel_item sel_item nil)
             (if (/= wh_next 1) (setq sel_list nil))
             (if sel_list
                (progn
                   (setq n 0 new_list '())
                   (repeat (length sel_list)
                      (setq mth (nth n sel_list))
                      (setq new_list (append new_list (list (atoi(col_strtonum mth)))))
                      (setq n (1+ n))
                   )
                   (setq sel_list new_list)
                )
             )
           )
         )
      ) ; end progn
   ) ; end if - ss
   (if sel_list
      (ce_ss sel_list)
   ) ; end if - sel_list
   (lisp_reco)
   (princ)
) ; end c:ec ()

   (defun ce_ss (sel_list / n e_col e_ss temp col_lst k la tss l c_txt)
         (setq n 0)
         (repeat (length sel_list)
            (setq e_col (nth n sel_list))
            (setq e_ss (ssget "x" (list (cons 62 e_col))))
            (if (not e_ss) (setq e_ss (ssadd)))
            (setq temp (tblnext "layer" T))
            (if (= (cdr (assoc 62 temp)) e_col)
               (setq col_lst (list (cdr (assoc 2 temp))))
               (setq col_lst '())
            )
            (while temp
               (setq temp (tblnext "layer"))
               (if (= (cdr (assoc 62 temp)) e_col)
                  (setq col_lst (append col_lst (list (cdr (assoc 2 temp)))))
               )
            )
            (if (> (length col_lst) 0)
               (progn
                  (setq k 0)
                  (repeat (length col_lst)
                     (setq la (nth k col_lst))
                     (setq tss (ssget "x" (list (cons -4 "<AND")
                                                (cons 8 la) (cons 62 256)
                                                (cons -4 "AND>")
                     )         )          )
                     (if tss
                        (progn
                           (setq l 0)
                           (repeat (sslength tss)
                              (setq e_ss (ssadd (ssname tss l) e_ss))
                              (setq l (1+ l))
                           )
                        )
                     )
                     (setq k (1+ k))
                  ) ; end repeat
               )
            ) ; end if - col_lst
            (if e_ss
               (progn
                  (setq c_txt (strcase (col_numtostr e_col)))
                  (princ (strcat "\n*" c_txt "* color is erased."))
                  (command "erase" e_ss "")
               )
            )
            (setq n (1+ n))
         ) ; end repeat
   ) ; end ce_ss ()

;;-------------------------------------------------------------------------;;
;; Erase to be all entities.

(defun c:ALL_ERASE ()
   (cadpl)
   (print ">> All Erase")
   (lisp_init)
   (initget "Yes No")
   (setq inp (getkword "모든 객체 삭제 <Y>es/No: "))
   (if inp nil (setq inp "Yes"))
   (if (= inp "Yes")
      (command "erase" "all" "")
   )
   (lisp_reco)
   (princ)
) ; end c:ea ()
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

;;----------------------------------------------------------------------;;
;; Make list selected item from current list box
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

;;-------------------------------------------------------------------------;;
;; Get color list in current drawing.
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
;;-------------------------------------------------------------------------;;
(princ)