;;-------------------------------------------------------------------------;;
;; DWG file make to drawing entities in selected layer.
;; 1993. 12. 6. => 12. 8.
;; Revision 1994. 2. 22.

(defun c:FILE_MAKE_TOOLS ()
   ;; main function.

   ;;----------------------------------------------------------------------;;

   (cadpl)
   (print ">> File Make Tools")
   (lisp_init)
   (setvar "cmdecho" 0)
   (setvar "blipmode" 0)
   (setq cu_osm (getvar "osmode"))
   (mlf_main)
   (unload_dialog mlf_id)
   (setvar "blipmode" 1)
   (lisp_reco)
   (princ)
) ; end c:mlf ()
   (defun mlf_main ()
      (setq mlf_id (load_dialog "mlf.dcl"))
      (setq wh_next 5 clear '(" "))
      (while (> wh_next 1)
         (if (not (new_dialog "mlf" mlf_id))
            (exit)
         )
         (mlf_dft)
         (if string (set_tile "sel_txt" string))
         (action_tile "sel_lay" "(setq method $key)(setq fmt_list clear)(act_layer)(setq fmt_list nil)")
         (action_tile "sel_blk" "(setq method $key)(setq fmt_list clear)(act_block)(setq fmt_list nil)")
         (action_tile "sel_ent" "(setq method $key)(act_entity)")
         (action_tile "dsp_list"  "(setq self $value)(mlf_grey)")
         (action_tile "add_lst"  "(setq fmt_list (make_sel_list self))(setq self nil)(mlf_dft)")
         (action_tile "sel_item"  "(setq self2 $value)(mlf_grey)")
         (action_tile "del_lst"  "(setq fmt_list (make_sel_list2 self2))(setq self2 nil)(mlf_grey)")
         (action_tile "sel_obj"  "(done_dialog 2)")
         (action_tile "rect"     "(setq sel_mth $key)")
         (action_tile "poly"     "(setq sel_mth $key)")
         (action_tile "select_ent" "(done_dialog 4)")
         (action_tile "f_name"   "(setq f_name (get_f_name))")
         (action_tile "pick_pt"  "(done_dialog 3)")
         (action_tile "oops_cmd" "(setq oops_cmd $value)")
         (action_tile "x_pt"     "(setq x_pt $value)")
         (action_tile "y_pt"     "(setq y_pt $value)")
         (action_tile "z_pt"     "(setq z_pt $value)")
         (action_tile "help"     "(help_sld \"cadph(mlf)\")")

         (setq wh_next (start_dialog))
         (cond
            ((= wh_next 2)
               (setq fmt_list (select_obj))
               (cadp_box "sel_item" fmt_list)
            )
            ((= wh_next 3)
               (mlf_point)
               (set_pt x_pt y_pt z_pt)
            )
            ((= wh_next 4)
               (setq fmt_list (select_ent))
               (if fmt_list
                  (setq string (strcat (itoa (sslength fmt_list))
                               " EA found."))
                  (setq string "0 EA found.")
               )
            )
            ((= wh_next 1)
               (make_dwg fmt_list)
            )
         ) ; end cond
      ) ; end while
   ) ; end mlf_main ()

   ;;-------------------------------------------------------------------;;
   ;; First of all, display the dialogue box.
   (defun mlf_dft ()
      (if method
         (set_tile method "1")
         (set_tile (setq method "sel_lay") "1")
      )
      (if sel_mth
         (set_tile sel_mth "1")
         (set_tile (setq sel_mth "rect") "1")
      )
      (cond
         ((= method "sel_lay") (act_layer))
         ((= method "sel_blk") (act_block))
         ((= method "sel_ent") (act_entity))
      )
      (if (not x_pt) (setq x_pt "0.0"))
      (if (not y_pt) (setq y_pt "0.0"))
      (if (not z_pt) (setq z_pt "0.0"))
      (if oops_cmd
         (set_tile "oops_cmd" oops_cmd)
         (set_tile "oops_cmd" (setq oops_cmd "1"))
      )
      (set_pt x_pt y_pt z_pt)
      (if f_name
         (set_tile "f_name_txt" f_name)
      )
   ) ; end mlf_dft ()

   ;;----------------------------------------------------------------------;;
   (defun get_f_name ( / name)
      (setq name (getfiled "Make dwg file as" "" "dwg" 1))
      (if name
         (set_tile "f_name_txt" name)
      )
      name
   )
   ;;----------------------------------------------------------------------;;
   ;; When Layer select button is on.
   (defun act_layer ()
      (mode_tile "dsp_list" 0)
      (mode_tile "lst_ctrl" 0)
      (mode_tile "ent_ctrl" 1)
      (make_lay_list)
      (setq dsp_list m_lay_list m_lay_list nil)
      (cadp_box "dsp_list" dsp_list)
      (if fmt_list (cadp_box "sel_item" fmt_list))
      (mlf_grey)
   ) ; end act_layer ()

   ;;----------------------------------------------------------------------;;
   ;; When Block select button is on
   (defun act_block ()
      (mode_tile "dsp_list" 0)
      (mode_tile "lst_ctrl" 0)
      (mode_tile "ent_ctrl" 1)
      (setq dsp_list (get_block))
      (cadp_box "dsp_list" dsp_list)
      (if fmt_list (cadp_box "sel_item" fmt_list))
      (mlf_grey)
   ) ; end act_block ()

   ;;----------------------------------------------------------------------;;
   ;; Make block list
   (defun get_block ( / blk_item blk_name blk_list)
      (setq blk_item (tblnext "BLOCK" T))
      (setq blk_name (cdr (assoc 2 blk_item)))
      (setq blk_list (list blk_name))
      (while blk_item
         (setq blk_item (tblnext "BLOCK"))
         (if blk_item
            (progn
               (setq blk_name (cdr (assoc 2 blk_item)))
               (setq blk_list (append blk_list (list blk_name)))
            ) ; end progn
         ) ; end if
      ) ; end while
      (if (and blk_list (>= (getvar "maxsort") (length blk_list)))
         (setq blk_list (acad_strlsort blk_list))
      )
      blk_list
   ) ; end get_block ()

   ;;----------------------------------------------------------------------;;
   ;; When Entity select button is on.
   (defun act_entity ()
      (mode_tile "ent_ctrl" 0)
      (mode_tile "dsp_list" 1)
      (mode_tile "lst_ctrl" 1)
      (if sel_mth
         (set_tile sel_mth "1")
         (set_tile (setq sel_mth "rect") "1")
      )
   ) ; end act_entity ()

   ;;----------------------------------------------------------------------;;
   ;; Setting x,y,z points edit box.

   (defun set_pt (x_pt y_pt z_pt / )
      (set_tile "x_pt" x_pt)
      (set_tile "y_pt" y_pt)
      (set_tile "z_pt" z_pt)
   ) ; end set_pt ()

   ;;----------------------------------------------------------------------;;
   ;; Make select layer list from layer list box to add list.
   (defun make_sel_list (string / temp_list pick_list pick item n)
      (if string
         (progn
            (setq temp_list nil)
            (setq pick_list '())
            (while (setq pick (read string))
               (setq pick_list (append pick_list (list pick)))
               (setq string (substr string (+ 2 (strlen (itoa pick)))))
            )
            (setq n 0)
            (while (< n (length dsp_list))
               (if (member n pick_list)
                  (progn
                     (setq item (nth n dsp_list))
                     (if (not (member item temp_list))
                        (setq temp_list (cons item temp_list))
                     )
                  )
               ) ; end if
               (setq n (1+ n))
            ) ; end while
            (if fmt_list
               (progn
                  (setq n 0)
                  (while (< n (length temp_list))
                     (if (nth n temp_list)
                        (if (not (member (nth n temp_list) fmt_list))
                           (setq fmt_list (cons (nth n temp_list) fmt_list))
                        )
                     )
                     (setq n (1+ n))
                  )
               )
               (setq fmt_list temp_list)
            )
         ) ; end progn
      ) ; end if
      (if (and fmt_list (>= (getvar "maxsort") (length fmt_list)))
         (setq fmt_list (acad_strlsort fmt_list))
      )
      (cadp_box "sel_item" fmt_list)
      fmt_list
   ) ; end make_sel_list ()

   ;;----------------------------------------------------------------------;;
   ;; Make select layer list from select layer list box to delete list.

   (defun make_sel_list2 (string / temp_list pick_list n item pick)
      (if string
         (progn
            (setq temp_list nil)
            (setq pick_list '())
            (while (setq pick (read string))
               (setq pick_list (append pick_list (list pick)))
               (setq string (substr string (+ 2 (strlen (itoa pick)))))
            )
            (setq n 0)
            (while (< n (length fmt_list))
               (if (not (member n pick_list))
                  (progn
                     (setq item (nth n fmt_list))
                     (if (not (member item temp_list))
                        (setq temp_list (cons item temp_list))
                     )
                  )
               ) ; end if
               (setq n (1+ n))
            ) ; end while
         ) ; end progn
      ) ; end if
      (if (and temp_list (>= (getvar "maxsort") (length temp_list)))
         (setq temp_list (acad_strlsort temp_list))
      )
      (cadp_box "sel_item" temp_list)
      temp_list
   ) ; end make_sel_list2 ()

   ;;----------------------------------------------------------------------;;
   ;; Make select layer list to send file by select object.

   (defun select_obj ( / ss n temp_list elist enlay item etype bname)
      (setq ss T)
      (while ss
         (setq ss (ssget))
         (if ss
            (cond
               ;; in case of select layer.
               ((= method "sel_lay")
                  (setq n 0 temp_list nil)
                  (repeat (sslength ss)
                     (setq elist (entget (ssname ss n)))
                     (setq enlay (cdr (assoc 8 elist)))
                     (if (not (member enlay temp_list))
                        (setq temp_list (cons enlay temp_list))
                     )
                     (setq n (1+ n))
                  )
               )
               ;; in case of select block.
               ((= method "sel_blk")
                  (setq n 0 temp_list nil)
                  (repeat (sslength ss)
                     (setq elist (entget (ssname ss n)))
                     (setq etype (cdr (assoc 0 elist)))
                     (if (= etype "INSERT")
                        (progn
                           (setq bname (cdr (assoc 2 elist)))
                           (if (not (member bname temp_list))
                              (setq temp_list (cons bname temp_list))
                           )
                        )
                     )
                     (setq n (1+ n))
                  )
               )
            ) ; end cond
         ) ; end if - ss
         (if fmt_list
            (progn
               (setq n 0)
               (repeat (length temp_list)
                  (setq item (nth n temp_list))
                  (if (not (member item fmt_list))
                     (setq fmt_list (cons item fmt_list))
                  )
                  (setq n (1+ n))
               )
            )
            (setq fmt_list temp_list)
         )
      ) ; end while
      fmt_list
   ) ; end select_obj ()

   ;;----------------------------------------------------------------------;;
   ;; Select entities
   (defun select_ent ( / pt1 echo ssc ssw p_list pt pbox sel wp_list)
      (cond
         ((= sel_mth "rect")
            (setq pt1 (getpoint "첫번째 코너: "))
            (setq echo   (s_rect pt1)
                  ssc    (nth 0 echo)
                  ssw    (nth 1 echo)
                  p_list (nth 2 echo)
                  pt     (nth 3 echo)
            )
            (if ssc
               (progn
                  (setq pbox (getvar "pickbox"))
                  (setvar "pickbox" 0)
                  (command "undo" "m")
                  (o_trim ssw p_list wp_list)
                  (setq sel otrim_ss otrim_ss nil)
                  (setvar "pickbox" pbox)
               ) ; end progn
            ) ; end if - ssc
         )
         ((= sel_mth "poly")
            (setq pt1 (getpoint "첫번째 코너: "))
            (setq echo    (s_poly pt1)
                  ssc     (nth 0 echo)
                  ssw     (nth 1 echo)
                  p_list  (nth 2 echo)
                  wp_list (nth 3 echo)
                  pt      (nth 4 echo)
            )
            (if ssc
               (progn
                  (setq pbox (getvar "pickbox"))
                  (setvar "pickbox" 0)
                  (command "undo" "m")
                  (o_trim ssw p_list wp_list)
                  (setq sel otrim_ss otrim_ss nil)
                  (setvar "pickbox" pbox)
               ) ; end progn
            ) ; end if - ssc
         )
      ) ; end cond
      sel
   ) ; end select_ent ()

   ;;----------------------------------------------------------------------;;
   ;; Select object by rectangle
   (defun s_rect (pt1 / pt2 d1 ang pt3 pt4 ssc ssw pt echo p_list)
      (initget 1)
      (setq pt2 (getcorner pt1 "\n두번째 코너: "))
      (setq d1  (distance pt1 pt2))
      (setq ang (angle pt1 pt2))
      (setq pt3 (polar pt1 ang 0.01))
      (setq pt4 (polar pt1 ang (- d1 0.01)))
      (setq ssc (ssget "c" pt3 pt4))
      (setq ssw (ssget "w" pt1 pt2))
      (setq p_list (list pt1 (list (car pt1) (cadr pt2))
                         pt2 (list (car pt2) (cadr pt1))))
      (setq pt (polar pt1 ang (/ d1 2)))
      (setq echo (list ssc ssw p_list pt))
      echo
   ) ; end s_rect ()

   ;;----------------------------------------------------------------------;;
   ;; Select object by polygon.
   (defun s_poly (pt1 / pt p_list wp_list ptc ang ang1
                         n d1 pt2 d2 dist ssc ssw echo)
      (setq pt pt1)
      (setq p_list (list pt))
      (setq fmt_list '())
      (setq wp_list '())
      (setq ptc T)
      (while ptc
         (initget "C")
         (setq ptc (getpoint pt "\n다음점/(C)lose: "))
         (if ptc
            (progn
               (if (/= ptc "C")
                  (progn
                     (setq ang  (+ (angle pt ptc) (dtr 45)))
                     (setq ang1 (- (angle pt ptc) (dtr 90)))
                     (setq fmt_list  (append fmt_list (list (polar pt ang 0.01))))
                     (setq wp_list (append wp_list (list (polar pt ang1 0.1))))
                     (setq p_list  (append p_list (list ptc)))
                     (grdraw pt ptc 7 1)
                     (setq pt ptc)
                  )
                  (progn
                     (setq ang  (+ (angle pt pt1) (dtr 45)))
                     (setq ang1 (- (angle pt pt1) (dtr 90)))
                     (setq fmt_list  (append fmt_list (list (polar pt ang 0.01))))
                     (setq wp_list (append wp_list (list (polar pt ang1 0.1))))
                     (grdraw pt pt1 7 1)
                     (setq ptc nil)
                  )
               ) ; end if - ptc="C"
            )
            (progn
               (setq ang  (+ (angle pt pt1) (dtr 45)))
               (setq ang1 (- (angle pt pt1) (dtr 45)))
               (setq fmt_list  (append fmt_list (list (polar pt ang 0.01))))
               (setq wp_list (append wp_list (list (polar pt ang1 0.1))))
               (grdraw pt pt1 7 1)
            )
         ) ; end if - ptc
      ) ; end while
      (setq ssc (ssget "cp" fmt_list))
      (setq ssw (ssget "wp" wp_list))
      (setq pt1 (nth 0 fmt_list))
      (setq n 0 d1 0)
      (repeat (- (length fmt_list) 1)
         (setq n (1+ n))
         (setq pt2 (nth n fmt_list))
         (setq d2 (distance pt1 pt2))
         (if (< d1 d2)
            (setq dist d2 pt pt2)
         )
         (setq d1 d2)
      )
      (setq pt (polar pt1 (angle pt1 pt) (/ dist 2)))
      (setq echo (list ssc ssw p_list wp_list pt))
      echo
   ) ; end s_poly ()

   ;;----------------------------------------------------------------------;;
   ;; Get point to wblock base point.
   (defun mlf_point ( / pick_pt)
      (setvar "osmode" 32)
      (setq pick_pt nil)
      (while (not pick_pt)
         (setq pick_pt (getpoint "\n위치: "))
      )
      (setvar "osmode" cu_osm)
      (setq x_pt (rtos (car   pick_pt)))
      (setq y_pt (rtos (cadr  pick_pt)))
      (setq z_pt (rtos (caddr pick_pt)))
   ) ; end mlf_point ()

   ;;----------------------------------------------------------------------;;
   ;; Check the insert point value.

   (defun chk_point (pnt / com flag str1 str2 str3)
      (setq com (read pnt))
      (if (numberp com)
         (setq flag "true")
         (progn
            (setq str1 "Invailid point data..."
                  str2 "\nInput data must not string."
                  str3 (strcat str1 str2)
            )
            (alert str3)
            (setq flag nil)
         )
      )
      flag
   ) ; chk_point ()

   ;;----------------------------------------------------------------------;;
   ;; Setting add list and delete list button enable or disable.

   (defun mlf_grey ()
      (if self
         (mode_tile "add_lst" 0)
         (mode_tile "add_lst" 1)
      )
      (if self2
         (mode_tile "del_lst" 0)
         (mode_tile "del_lst" 1)
      )
   ) ; end mlf_grey ()

   ;;----------------------------------------------------------------------;;
   ;; Make wblock with selected layer entities.

   (defun make_dwg (fmt_list / flag ins_pt n ssa lay ss k ename)
     (if f_name
       (if (chk_point x_pt)
         (if (chk_point y_pt)
           (if (chk_point z_pt)
             (if fmt_list
               (progn
                 (setq ins_pt (strcat x_pt "," y_pt "," z_pt))
                 (cond
                   ((= method "sel_lay")
                     (setq n 0 ssa (ssadd))
                     (repeat (length fmt_list)
                       (setq lay (nth n fmt_list))
                       (setq ss  (ssget "x" (list (cons 8 lay))))
                       (if ss
                         (progn
                           (setq k 0)
                           (repeat (sslength ss)
                             (setq ename (ssname ss k))
                             (setq ssa (ssadd ename ssa))
                             (setq k (1+ k))
                           )
                         )
                       )
                       (setq n (1+ n))
                     ) ; end repeat
                   ) ; end sel_lay
                   ((= method "sel_blk")
                     (setq n 0 ssa (ssadd))
                     (repeat (length fmt_list)
                       (setq blk (nth n fmt_list))
                       (setq ss  (ssget "x" (list (cons 0 "INSERT")
                                                  (cons 2 blk))))
                       (if ss
                         (progn
                           (setq k 0)
                           (repeat (sslength ss)
                             (setq ename (ssname ss k))
                             (setq ssa (ssadd ename ssa))
                             (setq k (1+ k))
                           )
                         )
                       )
                       (setq n (1+ n))
                     ) ; end repeat
                   ) ; end sel_blk
                   ((= method "sel_ent")
                      (setq ssa fmt_list)
                   )
                 ) ; end cond
                 (if ssa
                   (progn
                     (if (findfile f_name)
                       (command "wblock" f_name "y" "" ins_pt ssa "")
                       (command "wblock" f_name     "" ins_pt ssa "")
                     )
                     (if (= oops_cmd "1") (command "oops"))
                     (if (= method "sel_ent")
                        (progn (setq fmt_list nil)(command "undo" "b")(redraw)))
                   )
                 )
               ) ;end progn
               (alert "Entity does not select.")
             ) ; end if - fmt_list
           ) ; end if - z_pt
         ) ; end if - y_pt
       ) ; end if - x_pt
       (alert "Block name is not specified.")
     ) ; end if - f_name
   ) ; end make_dwg ()
   ;; selected object trim by rectangle / polygon.

   (defun o_trim (ssw p_list wp_list
                    / n m l len p1 p2 ssw ssf no e_list sp ep ip)
       (setq n -1 m 0 len (length p_list))
       (repeat len
          (setq p1 (nth (setq n (1+ n)) p_list))
          (if (/= len (1+ n))
             (setq p2 (nth (setq m (1+ m)) p_list))
             (setq p2 (nth 0 p_list))
          )
          (setq ssf (ssget "f" (list p1 p2)))
          (if ssf
             (progn
                (setq ssf (chk_line ssf))
                (if (and ssf (> (sslength ssf) 0))
                   (progn
                      (setq no -1)
                      (repeat (sslength ssf)
                         (setq no (1+ no))
                         (setq e_list (entget (ssname ssf no)))
                         (setq sp (cdr (assoc 10 e_list))
                               ep (cdr (assoc 11 e_list)))
                         (setq ip (inters p1 p2 sp ep))
                         (command "break" ip ip)
                      )
                   )
                ) ; end if - chk_line ssf
             )
          ) ; end if - ssf
       ) ; end repeat - len
       (if wp_list
          (setq otrim_ss (ssget "wp" wp_list))
          (setq otrim_ss (ssget "w" (nth 0 p_list) (nth 2 p_list)))
       )
   ) ; end o_trim ()

   (defun chk_line (ss / n e_list e_type temp)
      (setq n 0 temp (ssadd))
      (repeat (sslength ss)
         (setq e_list (entget (ssname ss n)))
         (setq e_type (cdr (assoc 0 e_list)))
         (if (= e_type "LINE")
            (setq temp (ssadd (ssname ss n) temp))
         )
         (setq n (1+ n))
      )
      temp
   )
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
