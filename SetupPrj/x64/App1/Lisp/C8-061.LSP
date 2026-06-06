;;-------------------------------------------------------------------------;;
;;  User Make Block Program
;;  Date   : 1993.12.8

(defun usb_main_1 ()
  (mode_tile usb_key 4)
  (setq usb_key $key)
  (setq b_name (usb_name usb_key))
  (mode_tile usb_key 4)
)
(defun usb_main ( / cmde b_name name d_list 1st_list icon_lst icon temp)
   (setq icon_lst '("0" "1" "2" "3" "4" "5" "6" "7" "8"))
   (setq usb_id (load_dialog "usb.dcl"))
   (if (<  usb_id 0) (exit))
   (setq wh_next 5)
   (while (> wh_next 1)
      (if (/= multy "1")
         (progn          ; Multiple select is impossible in the list box
            (if (not (new_dialog "usb1" usb_id))
               (exit)
            )
         )
         (progn          ; Multiple select is possible in the list box
            (if (not (new_dialog "usb2" usb_id))
               (exit)
            )
         )
      )
      (setq b_list (blist_dfs))          ; Read usb.dfs
      (setq 1st_list (usb_dft b_list))  ; Display the last list
      (cond
         ((= wh_next 5)
            (mode_tile "b_name" 2))     ; First of all, focus to "b_name"
         ((= wh_next 9)
            (mode_tile "w_name" 2))
      )
      (foreach icon icon_lst
        (action_tile (strcat "ic" icon) "(usb_main_1)")
      )
      (action_tile "b_name"   "(setq b_name (strcase $value))")   ; Insert block name
      (action_tile "w_name"   "(setq b_name (strcase $value))")  ; Input wblock name
      (action_tile "make_blk" "(done_dialog 2)")         ; Make block
      (action_tile "ops"      "(setq ops       $value)") ; Oops command
      (action_tile "m_ins"    "(setq m_ins     $value)") ; Multiple insert
      (action_tile "prev"     "(prev_img b_list)")    ; Previous image_icon
      (action_tile "next"     "(next_img b_list)")    ; Next image_icon
      (action_tile "sc_fac"   "(setq sc_fac $value)")
      (action_tile "r_ang"    "(setq r_ang  $value)")
      (action_tile "ins_blk"  "(done_dialog 3)")         ; Insert block
      (action_tile "del_blk"  "(done_dialog 4)")         ; Delete block
      (action_tile "multy"    "(setq multy $value)(done_dialog 6)") ; Multy select is possible
      (action_tile "lst_blk"  "(setq pick (sel_list $value))(setq b_name (setting1 pick))(usb_grey)")         ;Select item from list box
      (action_tile "help"     "(help_sld \"cadph(usb)\")")

      (setq wh_next (start_dialog))
       (cond
         ((= wh_next 2)
            (setq temp (m_block b_name b_list))    ; Make block
            (setq b_name (car  temp))
            (setq b_list (cadr temp))
         )
         ((= wh_next 3)
            (ins_blk b_name) ; Insert block
            (setq pick nil)
         )
         ((= wh_next 4)
            (setq d_list pick
                  b_list (usb_del_list d_list b_list) ; Delete block
                  pick   nil
                  b_name nil
            )
         )
      ) ; end cond
   ) ; end while
 ) ; end usb_main ()
 ;;----------------------------------------------------------------------;;
;; When list_box is active, set_tile "b_name", "image_button".
 (defun setting1 (pick / b_name)
   (setq b_name  (car pick))
   (set_tile "b_name" b_name)
   (set_tile "w_name" b_name)
   (setting2 b_name)
   b_name
 )
 ;;----------------------------------------------------------------------;;
;; When block name decided, setting the image_button.
 (defun setting2 (name9 / numth compare num1 num2 img_list
                         n str1 str2)
   (setq numth    -1
         img_list nil)
   (while (/= name9 compare)
      (setq numth   (1+ numth)
            compare (nth numth b_list)
      )
   )
   (setq num1 (/ numth 9)
         num2 (* num1  9))
   (sub_list b_list num2 9)
   (setq img_list subn_list subn_list nil)
   (img_ctrl img_list)
   (setq n    0
         str2 "il0")
   (while (/= name9 (get_tile str2))
      (setq n    (1+ n)
            str1 (itoa n)
            str2 (strcat "il" str1)
      )
   )
   (setq str3 (itoa n)
         usb_key  (strcat "ic" str3))
   (mode_tile usb_key 4)
   (button_ctrl b_list num2)
   img_list
 ) ; end setting2 ()
 ;;----------------------------------------------------------------------;;
;; When image_button is active, set_tile "b_name", "lst_blk".
 (defun usb_name (usb_key / num_str b_name text_na)
   (setq num_str (substr usb_key 3)
         text_na (strcat "il" num_str)
         b_name (get_tile text_na)
   )
   (set_tile "b_name" b_name)
   (set_tile "w_name" b_name)
   (setq pick (list b_name))
   (setq focus (itoa (wh_focus b_name b_list)))
   (set_tile "lst_blk" focus)
   b_name
 )
 ;;----------------------------------------------------------------------;;
;; For the first time, display the last list
 (defun usb_dft (b_list / focus 1st_list)
   (if b_list
      (progn
         (if b_name
            (progn
               (set_tile "b_name" b_name)   ; Block name
               (set_tile "w_name" b_name)
               (setq pick (list b_name))
               (setq focus (itoa (wh_focus b_name b_list)))
               (set_tile "lst_blk" focus)
               (setq 1st_list (setting2 b_name))
            )
            (progn
               (setq b_name (car b_list)
                     pick   (list b_name))
               (set_tile "b_name" b_name)
               (set_tile "w_name" b_name)
               (set_tile "lst_blk" "0")
               (sub_list b_list 0 9)
               (setq 1st_list subn_list subn_list nil)
               (img_ctrl 1st_list)
               (setq usb_key "ic0")
               (mode_tile usb_key 4)
               (button_ctrl b_list 0)
            )
         ) ; end if - b_name
      ) ; end progn
   ) ; end if - b_list
   (if b_name (set_tile "w_name" b_name))
   (if ops
      (set_tile "ops" ops)
      (set_tile "ops" (setq ops "1"))
   )
   (if sc_fac
      (set_tile "sc_fac" sc_fac)
      (set_tile "sc_fac" (setq sc_fac "1.0"))
   )
   (if r_ang
      (set_tile "r_ang" r_ang)
      (set_tile "r_ang" (setq r_ang "0"))
   )
   (if m_ins
      (set_tile "m_ins" m_ins)
      (set_tile "m_ins" (setq m_ins "0"))
   )
   (if multy
      (set_tile "multy" multy)
      (set_tile "multy" (setq multy "0"))
   )
   (mode_tile "sc_fac"  0)           ; Disable to Scale factor button
   (mode_tile "r_ang"   0)           ; Disable to Rotation angle button
   (mode_tile "del_blk" 0)           ; Disable to Delete block button
   (mode_tile "ins_blk" 0)           ; Disable to Insert block button
   1st_list
 ) ; end default ()
 ;;----------------------------------------------------------------------;;
;; Read usb.dfs for default.
 (defun blist_dfs ( / b_list1 fd file r_line name)
   (setq b_list1 nil)
   (setq file (findfile  (strcat cadp_path "\\libr\\user\\usb.dfs")))
   (if file
      (progn
         (setq fd (open file "r"))
         (while  (setq r_line (read-line fd))
            (setq name (strcase r_line))
            (if (not (member name b_list1))
               (setq b_list1 (cons name b_list1))
            )
         )
         (setq fd (close fd))
         (if (and b_list1 (>= (getvar "maxsort") (length b_list1)))
            (setq b_list1 (acad_strlsort b_list1))
         )
         (if b_list1
            (cadp_box "lst_blk" b_list1)
         )
      ) ; end progn
   ) ; end if
   b_list1
 ) ; end blist_dfs ()
 ;;----------------------------------------------------------------------;;
;; Save the current list to file.  Null lists are allowed.
 (defun usb_save_list (b_list3 / fd)
   (setq fd (open (strcat cadp_path "\\libr\\user\\usb.dfs") "w"))
   (if b_list3 (foreach n b_list3 (write-line n fd)))
   (setq fd (close fd))
   (setq b_list b_list3)
   b_list
 ) ; end usb_save_list ()
 ;;----------------------------------------------------------------------;;
;; Make block after check to block name, selection set
 (defun m_block (b_name b_list / ins_pt sel_set b_list2 flag)
   (initget 1)
   (setq b_name (substr b_name 1 8)
         b_list2 b_list
   )
   (if (setq flag (chk_bname b_name b_list2))  ; Check block name
      (progn
         (setq sel_set (zoom_box))
         (command "ZOOM" "W" ll ur)
         (setq ins_pt (getpoint "Insertion base point : "))
         (setq bin_name (strcat cadp_path "\\libr\\user\\" b_name))
         (setq b_list (usb_make b_name bin_name ins_pt sel_set flag b_list))
      ) ; end progn
      (setq b_name nil)
   ) ; end if
   (list b_name b_list)
 ) ; end m_block ()
 ;;----------------------------------------------------------------------;;
;;                                                                         ;;
;;      ZOOM Window like ZOOM Dynamic except done on current display       ;;
;;      doesn't handle keyboard except space, return and arrow keys        ;;
;;                                                                         ;;
;;----------------------------------------------------------------------;;
 (defun zoom_box ( / inp loop
              sc_size vi_size prev pt source sel_set)
   (setq center  (getvar "VIEWCTR")      ; center point of current viewport
         sc_size (getvar "SCREENSIZE")   ; screen size of current viewport
         vi_size (getvar "VIEWSIZE"))    ; height of current viewport
   (setvar "LASTPOINT" (setq prev center))        ; try to re-center cursor
   (setq aspect (/ (cadr sc_size) (car sc_size))) ; screen aspect ratio
   (setq deltax (* 0.3 vi_size))                  ; use 1/4 screen box
   (setq arm  (* 0.1 deltax)
         mode 0                    ; initially in box move mode
         loop T)
   (usb_defbox)
   (while loop
      (setq inp (grread T))              ; get input, tracking
      (setq source (car inp) pt (cadr inp))  ; isolate source or point
      (cond ((= source 3)                ; "pick" button?
               (usb_cenx) (usb_arrow)            ; erase old & draw new or vice versa
               (setq mode (- 1 mode))    ; toggle box mode
               (setvar "LASTPOINT" center)) ; try to re-center cursor
            ((= source 5)                ; tracking point?
               (if (or (/= (car  prev) (car  pt)) ; if it moved
                       (/= (cadr prev) (cadr pt)))
               (progn                    ; change or move box
                  (if (= mode 0)
                     (setq center pt)
                     (setq deltax (+ deltax (- (car pt) (car prev)))))
                  (setq prev pt)
                  (usb_drawbox)              ; erase old box
                  (usb_defbox)               ; set new center/size and draw
               )))
            ((or (and (= source 6) (= pt 0))     ; button 1, or
                 (and (= source 2)               ; keyboard and
                      (or (= pt 13) (= pt 32)))) ; CR or blank?
               (usb_drawbox)                 ; erase old box
               (setq sel_set (ssget "w" ll ur))
               (if (not (chk_sel sel_set))
                  (while (not sel_set)        ; Check selection set
                     (setq sel_set (zoom_box))
                  )
               )
               (setq loop nil))          ; exit
            (T                           ; any other grread value
               (usb_drawbox)                 ; erase old box
            )
      )
   )
   sel_set
 )
 ;;----------------------------------------------------------------------;;
 (defun usb_defbox (/ inp)                    ; redefine box parameters & draw
   (setq deltay (* deltax aspect))       ; assume deltax & center were
   (setq inp (grread T))                 ; get input, tracking
   (setq xcen (car center) ycen (cadr center))  ; reset in higher level
   (setq lx (- xcen deltax) ux (+ xcen deltax)) ; lower/upper X/Y for box
   (setq ly (- ycen deltay) uy (+ ycen deltay))
   (setq ll (list lx ly) ul (list lx uy))  ; corners of box
   (setq ur (list ux uy) lr (list ux ly))
   (setq yp (+ ycen arm) ym (- ycen arm)) ; upper/lower Y for cross and arrow
   (setq a1 (list (- ux arm) yp) a2 (list (- ux arm) ym)) ; left arrow tips
   (setq a3 (list (- ux arm arm) ycen))  ; arrow tail
   (setq a4 (list ux ycen))              ; right end of all three
   (setq x1 (list (- xcen arm) ym) x2 (list (+ xcen arm) yp))  ; ends of X
   (setq x3 (list (- xcen arm) yp) x4 (list (+ xcen arm) ym))
   (usb_drawbox)
 )
 ;;----------------------------------------------------------------------;;
 (defun usb_drawbox ()
   (grdraw ll ul -1)  (grdraw ul ur -1)
   (grdraw ur lr -1)  (grdraw lr ll -1)
   (if (= mode 0) (usb_cenx) (usb_arrow))
 )
 ;;----------------------------------------------------------------------;;
 (defun usb_cenx ()                           ; draw center X
   (grdraw x1 x2 -1)  (grdraw x3 x4 -1)
 )
 ;;----------------------------------------------------------------------;;
 (defun usb_arrow ()                          ; draw sizing arrow
   (grdraw a1 a4 -1)  (grdraw a2 a4 -1)  (grdraw a3 a4 -1)
 )
 ;;----------------------------------------------------------------------;;
;; Check block name for file name
 (defun chk_bname (b_name b_list2 / flag exist)
   (setq flag nil)
   (if (wcmatch b_name "*[] `#`@`.`?`*`~`[`,`'!%^&()+={}|`\\:;\"<>/]*")
      (progn
        (alert "Invalid characters in block name.")  ; Invaild string
        (setq wh_next 9)
        (setq flag nil)
      )
      (progn
         (if (= b_name "")
            (progn
              (alert "Null Block name is not allowed.")  ; Null string
              (setq wh_next 9)
              (setq flag nil)
              ;(exit)
            )
            (progn
               (setq exist (findfile (strcat cadp_path "\\libr\\user\\" b_name ".dwg")))
               (if (or (member b_name b_list2) exist)
                  (progn
                     (if (not (new_dialog "bn_exist" usb_id)) ; Exist block
                        (exit)
                     )
                     (action_tile "yes" "(done_dialog 7)")
                     (action_tile "no"  "(done_dialog 0)")
                     (if (= (start_dialog) 7)
                        (setq flag 1)             ; In case of Replace block
                        (setq flag nil wh_next 9) ; Re-input block name
                     )
                  ) ; end progn
                  (setq flag 0) ; In case of making new block
               ) ; end if - Exist block
            ) ; end progn
         ) ; end if - Null string
      ) ; end progn
   ) ; end if - invalid string
   flag
 ); end chk_bname()
 ;;----------------------------------------------------------------------;;
;; Make new or redefine block
 (defun usb_make (b_name bin_name ins_pt sel_set flag b_list
           / file   cmd1   cmd2    cmd3 sld_file col
             vsize  psize  p1 p2 p3 p4 ess)
   (if (= flag 1)
      (command "wblock" bin_name "y" "" ins_pt sel_set "") ; Replace block
      (command "wblock" bin_name     "" ins_pt sel_set "") ; Make new block
   )
   (if (= ops "1")
      (command "oops")
   )
   (setq col (getvar "cecolor"))
   (command "color" 1)
   (setq vsize (getvar "viewsize"))
   (setq psize (/ vsize 20))
   (setq p1 (polar ins_pt (dtr 135) psize))
   (setq p2 (polar ins_pt (dtr 225) psize))
   (setq p3 (polar ins_pt (dtr 315) psize))
   (setq p4 (polar ins_pt (dtr 45)  psize))
   (command "line" p1 p3 "")
   (setq ess (ssget "l"))
   (command "line" p2 p4 "")
   (setq ess (ssadd (entlast) ess))
   (setq b_list (acad_strlsort (append b_list (list b_name))))
   (command "mslide" (strcat cadp_path "\\libr\\user\\" b_name))
   (command "erase" ess "")
   (command "zoom" "p")
   (usb_save_list b_list)
   (cadp_box "lst_blk" b_list)
   (setvar "cecolor" col)
   (setq sld_file nil)
   b_list
 ) ; end usb_make ()
 ;;----------------------------------------------------------------------;;
;; Check selection set
 (defun chk_sel (sel_set / flag2)
   (if (= sel_set nil)
      (progn
         (alert "Entity does not selected.")  ; Null selection
         (setq flag2 nil)
      )
   )
   flag2
 )
 ;;----------------------------------------------------------------------;;
;; Insert block to current drawing
 (defun ins_blk (name / b_name1  sc_fac1  r_ang1
                       f_name1  pt       flag)
   (if (setq flag (chk_insname name))
      (progn
         (if (check sc_fac)
            (progn
               (if (check r_ang)
                  (progn
                     (setq b_name1 (strcat cadp_path "\\libr\\user\\" name)
                           r_name  (strcat name "=" b_name1)
                           sc_fac1 (read sc_fac)
                           r_ang1  (read r_ang)
                           f_name1 (strcat  b_name1 ".dwg")
                     )
                     (if (findfile f_name1)
                        (progn
                           (setq pt (list 0 0))
                           (if (= m_ins "0")
                              (progn
                                 (setq pt (getpoint "\n>> Pick insert point [1.P] : "))
                                 (terpri)
                                 (if (= flag 0)
                                    (command "insert" b_name1 pt sc_fac1 "" r_ang1)
                                    (command "insert" r_name  pt sc_fac1 "" r_ang1)
                                 )
                              )
                              (progn
                                 (while pt
                                    (setq pt (getpoint "\n>> Pick insert point [1.P] : "))
                                    (terpri)
                                    (if pt
                                       (progn
                                          (if (= flag 0)
                                             (command "insert" b_name1
                                                      pt sc_fac1 "" r_ang1)
                                             (command "insert" r_name
                                                      pt sc_fac1 "" r_ang1)
                                          )
                                       )
                                    )
                                 ) ; end while
                              ) ; end progn
                           ) ; end if - m_ins
                        ) ; end progn
                        (progn
                        (alert (strcat "Can't not open file " f_name1 "."))
                        (setq b_name nil))
                     ) ; end if - block file find
                  ) ; end progn
               )
            ) ; end if - check r_ang
         ) ; end if - check sc_fac
      ); end progn - check name
      (setq b_name1 nil)
   )
 ) ; end ins_blk ()
;;----------------------------------------------------------------------;;
;; Make list selected item from current list box
 (defun sel_list (self_1 / m_list  self_list self_no
                         self1   n         item1    b_name)
   (setq m_list    nil
         self_list nil
         self1     self_1)
   (if (/= self1 nil)
      (progn
         (while (setq self_no (read self1))
            (setq self_list (cons self_no self_list))
            (setq self1 (substr self1 (+ 2 (strlen (itoa self_no)))))
         )
         (setq n 0)
         (while (< n (length b_list))
            (if (member n self_list)
               (progn
                  (setq item1 (nth n b_list))
                  (if (= (member item1 m_list) nil)
                     (setq m_list (cons item1 m_list))
                  )
               )
            ) ; end if
            (setq n (1+ n))
         ) ; end while
      ) ; end progn
      (setq m_list nil)
   ) ; end if
   (if (and m_list (>= (getvar "maxsort") (length m_list)))
      (setq m_list (acad_strlsort m_list))
   )
   (if (= 1 (length m_list))
      (progn
         (setq b_name (car m_list))
         (set_tile "b_name" b_name)
         (set_tile "w_name" b_name)
      )
   )
   m_list
 ) ; end sel_list ()
 ;;----------------------------------------------------------------------;;
;; Delete list and block file selected item from current list box
 (defun usb_del_list (d_list b_list / num     item    u_list
                                      b_name)
   (setq num 0)
   (while (< num (length b_list))
      (setq item (nth num b_list))
      (if (= (member item d_list) nil)
         (setq u_list (append u_list (list item)))
      )
      (setq num (1+ num))
   )
   (del_file d_list u_list) ; Delete slelcted block file
   (cadp_box "lst_blk" u_list) ; Display new list to current list box
   (setq b_list u_list
         u_list nil
         b_name nil
         self   "" )
   (usb_grey)    ; Control to Delete and Insert button
   b_list
)
 ;;----------------------------------------------------------------------;;
;; Delete slelcted block file
 (defun del_file (d_list u_list / len      m        f_name2  f_name3
                                  file1    file2    cmd1     cmd2)
   (textscr)
   (setq len (length d_list))
   (setq m 0)
   (repeat len
      (setq f_name2 (nth m d_list)
            f_name3 (strcat cadp_path "\\libr\\user\\" f_name2 ".*")
      )
      (setq cmd1 (strcat "del " f_name3))
      (command "shell" cmd1)
      (setq m (1+ m))
   ) ; end repeat
   (if u_list
      (usb_save_list u_list)
      (progn
         (setq cmd1 (strcat "del " cadp_path "\\libr\\user\\usb.dfs"))
         (command "shell" cmd1)
      )
   )
) ; end del_file ()
 ;;----------------------------------------------------------------------;;
;; Check insert block name - invalid string / null string / existing block
 (defun chk_insname (name / flag)
   (setq flag nil)
   (if (wcmatch name "*[] `#`@`.`?`*`~`[`,`'!%^&()+={}|`\\:;\"<>/]*")
      (progn
        (alert "Invalid characters in block name.")  ; Invaild string
        (setq wh_next 5)
        (setq flag nil)
      )
      (progn
         (if (= name "")
            (progn
              (alert "Null Block name is not allowed.")  ; Null string
              (setq wh_next 5)
              (setq flag nil)
              (exit)
              (stop)
            )
            (progn
               (setq blk_list T name_list '())
               (while blk_list
                  (if (= blk_list T)
                     (setq blk_list (tblnext "block" t))
                  )
                  (setq blk_list (tblnext "block"))
                  (setq blk_name (cdr (assoc 2 blk_list)))
                  (setq name_list (append name_list (list blk_name)))
               )
               (if (member name name_list)
                  (progn
                     (if (not (new_dialog "blk_exist" usb_id)) ; Exist block
                        (exit)
                     )
                     (action_tile "redefine" "(done_dialog 8)")
                     (action_tile "none"     "(done_dialog 0)")
                     (cond
                        ((= (start_dialog) 8)    ; In case of Redefine block
                           (setq flag 1)
                        )
                        ((= (start_dialog) 0)    ;In case of new block insert
                           (setq flag 0)
                        )
                     )
                  ) ; end progn
                  (setq flag 0) ; In case of insert new block
               ) ; end if - Exist block
            ) ; end progn
         ) ; end if - Null string
      ) ; end progn
   ) ; end if - invalid string
   flag
); end chk_insname()
 ;;----------------------------------------------------------------------;;
;; Check the scale factor and rotation angle value.
 (defun check (number / com act str1 str2 str3)
   (setq com (read number))
   (if (numberp com)
      (setq act "true")
      (progn
         (setq str1 "Invailid data..."
               str2 "\n>> Input data must not string."
               str3 (strcat str1 str2)
         )
         (alert str3)
         (setq act nil)
      )
   )
   act
)
 ;;----------------------------------------------------------------------;;
;; Control to Delete block and Insert block button - enable or disable
 (defun usb_grey ()
   (if (= (length pick) 0)
      (progn                             ; When none-highlight
         (mode_tile "del_blk" 1)         ; in block list box
         (mode_tile "ins_blk" 1)
         (mode_tile "b_name"  1)
         (mode_tile "sc_fac"  1)
         (mode_tile "r_ang"   1)
      )
      (progn                              ; When one-highlight
         (if (= (length pick) 1)          ; in block list box
           (progn
               (mode_tile "del_blk" 0)
               (mode_tile "ins_blk" 0)
               (mode_tile "b_name"  0)
               (mode_tile "sc_fac"  0)
               (mode_tile "r_ang"   0)
            )
            (progn                        ; When over two-highlight
               (mode_tile "del_blk" 0)    ; in block list box
               (mode_tile "ins_blk" 1)
               (mode_tile "b_name"  1)
               (mode_tile "sc_fac"  1)
               (mode_tile "r_ang"   1)
            )
         )
      ) ; end progn
   ) ; end if - length = 0
   self
)
 ;;----------------------------------------------------------------------;;
;; When Previous button is active.
 (defun prev_img (b_list / numth item compare num prev_list)
	(if b_list
	(progn
   (setq numth -1
         item  (get_tile "il0"))
   (while (/= item compare)
      (setq numth   (1+ numth)
            compare (nth numth b_list)
      )
   )
   (setq num (- numth 9))
   (sub_list b_list num 9)
   (setq prev_list subn_list subn_list nil)
   (img_ctrl prev_list)
   (button_ctrl b_list num)
   (setq prev_list nil)
   (mode_tile usb_key 4)
   )
   )
)
 ;;----------------------------------------------------------------------;;
;; When Next button is active.
 (defun next_img (b_list / numth item compare num next_list)
   (if b_list
   (progn
   (setq numth -1
         item  (get_tile "il8"))
   (while (/= item compare)
      (setq numth   (1+ numth)
            compare (nth numth b_list))
   )
   (setq num (1+ numth))
   (sub_list b_list num 9)
   (setq next_list subn_list subn_list nil)
   (img_ctrl next_list)
   (button_ctrl b_list num)
   (setq next_list nil)
   (mode_tile usb_key 4)
   )
   )
)
 ;;----------------------------------------------------------------------;;
;; Display to image_icon from the list box.
 (defun img_ctrl (list / n len i_name i_key1 i_key2)
   (setq n 0
         len (length list))
   (repeat 9
      (setq i_name (nth n list)
            i_key1 (strcat "ic" (itoa n))
            i_key2 (strcat "il" (itoa n))
      )
      (if i_name
         (progn
            (sld_image i_key1 (strcat cadp_path "\\libr\\user\\" i_name))
            (set_tile i_key2 i_name)
         )
         (progn
            (start_image i_key1)
            (fill_image 0 0 (dimx_tile i_key1) (dimy_tile i_key1) -2)
            (end_image)
            (set_tile i_key2 "")
         )
      ) ; end if
      (setq n (1+ n))
   ) ; end repeat
)

 (defun sub_list (s_list start length / new_item)
   (while (setq new_item (nth start s_list))
      (setq subn_list (append subn_list (list new_item))
            start    (1+ start)
      )
   )
)

;; Control to Previous and Next button - enable or disable
 (defun button_ctrl (b_list num1 / num2 num3 len)
   (setq num2 (- num1 9)
         num3 (+ num1 9)
         len  (length b_list)
   )
   (if (< num2 0)
      (mode_tile "prev" 1)
      (mode_tile "prev" 0)
   )
   (if (< num3 len)
      (mode_tile "next" 0)
      (mode_tile "next" 1)
   )
)

;;----------------------------------------------------------------------;;
;;------------------------------------------------------------------------;;
(defun c:User_LIBRARY ( / usb_id wh_next)
;; main function.
   (cadpl)
   (print ">> User Make Block")
   (lisp_init)
   (usb_main)
   (unload_dialog usb_id)
   (lisp_reco)
   (princ)
) ; end c:usb ()
(princ)

