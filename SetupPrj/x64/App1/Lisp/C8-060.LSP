
;--; BEAM7.LSP; BEAM Auto_Drawing program.
; TG KSSM HANGUL..; "  부    호"; "  형    태"; "  상  부 근"; "  하 부 근"; "  늑   근"
(defun bmbFnew (/ bmbFns)
  ; File name if = nil
  (if (= bmbFn nil)
    (progn
      ;  temp File name save..
      (setq bmbFns
            (getfiled " BEAM LIST NEW DRAW DRAW "
                      ; default File name
                      ;(strcat cadp7_path "/" "beam")
                      "beam"
                      "dat"  1
      )     )
      (if bmbFns
        (progn
          (setq bmbFn bmbFns bmbIP nil)
          ;(bmb_mode_Enable)
          (bmb_lst_ncre)
          ; list creat
      ) )
    )
    (progn
      ; input roturn check value.
      (if (= bmbIP T)
        (progn
          (if (not (new_dialog "beam_newmod" dcl_id)) (exit))
          (action_tile "beam_save"    "(done_dialog 1)")
          (action_tile "beam_discard" "(done_dialog 2)")
          (action_tile "beam_cancel"  "(done_dialog 3)")
          (setq run_if (start_dialog))
      ) )
      ; save + value delete.
      (if (or (= run_if 1) (= run_if 2) (/= bmbIP T))
        (progn ; start progn
          ; File save roturn
          (if (= run_if 1)
            (progn
              (bmb_Fls)         ; save sub function call.
              (setq bmbIP nil)  ; input value nil setting
            )
          )
          ; Value reinit .
          ;;;;;;;;(princ "\n reinit ")
          ; modify ....          ; modify ....

          ; File name input.
          (setq bmbFns
                (getfiled " BEAM LIST NEW DRAW DRAW "
                          ; default File name
                          bmbFn
                          "dat" 1
          )     )
          (if bmbFns
            (progn
              (setq bmbFn bmbFns bmbIP nil)
              (bmb_lst_ncre)
              ; list creat
            )
          ); end if
        ); end progn
      ); end if
    ); end progn
  )
  (if bmbfn (set_tile "bme_file_name" bmbfn))
  (princ)
)
(defun bmb_lst_ncre ()
  (setq bmb_lst bmb_lsto bmb_lsc 0)
  (bmb_updbox "bml_list1" bmb_lst bmb_lsc)
  (bmb_lst_set (car bmb_lst))
  (princ)
)
(defun bmbFopen ()
  ; File name if = nil
  (if (= bmbFn nil)
    (progn
      ;  temp File name save..
      (setq bmbFns
            (getfiled " BEAM LIST OPEN DRAW NAME "
                      ; default File name
                      ;(strcat cadp7_path "/" "beam")
                      "beam"
                      "dat" 0
      )     )
      ; File name input ok.
      (if (and bmbFns (findfile bmbFns))
        (progn
          ; File open load dialog new init........
          ; modify ...............................
          (setq bmbFn bmbFns)
          (if (and bmbFns (findfile bmbFn))
            (progn
              ; File open load dialog new init....
              ; modify ...........................
              (setq bmbFn bmbFns bmbIP nil bmb_lsc 0)
              ; File open ->
              ; read list, first record set.......
              (bmb_Flc)
              ; list box setting.. function call..
              (bmb_updbox "bml_list1" bmb_lst bmb_lsc)
              ; list box current setting..........
              (set_tile "bml_list1" "0")
              ; dialog box enable ................
              ;(bmb_mode_Enable)
              (bmb_lst_set (nth 0 bmb_lst))
            )
          ); end if
        )
      )
    )
    (progn
      ; input roturn check value.
      (if (= bmbIP T)
        (progn
          (if (not (new_dialog "beam_newmod" dcl_id)) (exit))
          (action_tile "beam_save"    "(done_dialog 1)")
          (action_tile "beam_discard" "(done_dialog 2)")
          (action_tile "beam_cancel"  "(done_dialog 3)")
          (setq run_if (start_dialog))
      ) )
      ; save + value delete.
      (if (or (= run_if 1) (= run_if 2) (/= bmbIP T))
        (progn ; start progn
          ; File save roturn
          (if (= run_if 1)
            (progn
              (bmb_Fls)         ; save sub function call.
              (setq bmbIP nil)  ; input value nil setting
            )
          )
          ; Value reinit .
          ;;;;;;;;(princ "\n reinit ")
          ; modify ....          ; modify ....

          ; File name input.
          (setq bmbFns
                (getfiled " BEAM LIST OPEN DRAW NAME "
                          ; default File name
                          bmbFn
                          "dat" 2
          )     )
          (if (and bmbFns (findfile bmbFn))
            (progn
              ; File open load dialog new init....
              ; modify .....
              (setq bmbFn bmbFns bmbIP nil bmb_lsc 0)
              ; File open -> read list, first record set.
              (bmb_Flc)
              ; list box setting.. function call..
              (bmb_updbox "bml_list1" bmb_lst bmb_lsc)
              ; list box current setting..........
              (set_tile "bml_list1" "0")
              ; dialog box enable ................
              ;(bmb_mode_Enable)
              (bmb_lst_set (nth 0 bmb_lst))
            )
          ); end if
        ); end progn
      ); end if
    ); end progn
  )
  (if bmbfn (set_tile "bme_file_name" bmbfn))
  (princ)
)
(defun bmb_updbox (listkey1 listval1 listloc1)
  (start_list listkey1)
  (mapcar 'add_list listval1)
  (end_list)
  (if listloc1 (set_tile listkey1 (itoa listloc1)))
)
(defun bmb_Flc () ; beam File open list creat....
  (setq bmb_lst '())
  (if (and (/= (findfile bmbFn) nil)
           (setq bmbFrp (open bmbFn "r"))
      )
    (progn
      ; Set bmbFrp <- File record point <- File description
      (while (setq bmbFlr (read-line bmbFrp))
        ; list attach
        (cond ((= (strlen bmbFlr) 108)
               ;(princ "\n File Convert 7.0 ") (princ bmbFlr)
              )
              ((= (strlen bmbFlr) 62)
               ;(princ "\n File Convert 7.0 ") (princ bmbFlr)
              )
              (t; File load skip
               ;(princ "\n File Convert no. ") (princ bmbFlr)
              )
        )
        (setq bmb_lst (append bmb_lst (list bmbFlr)))
      )
      (close bmbFrp) (setq bmbFrp nil) ; File point crear..
  ) )
  ;;;;(princ "\n File close ")
  (princ)
)

(defun bmb_Fls (/ bmbFns)
  (setq bmbFns
        (getfiled " BEAM LIST NEW DRAW DRAW "
                  ; default File name
                  ;(strcat cadp7_path "/" bmbFn)
                  bmbFn
                  "dat"  1
  )     )
  (if bmbFns
    (progn
      ; (setq bmbFn bmbFns bmbIP nil)
      (if ;(and (/= (findfile bmbFn) nil)
               (setq bmbFrp (open bmbFns "w"))
          ;)
        (progn
          ;;;;(princ "\n File save Ok!.")
          (if bmb_lst
            (progn
              (foreach n bmb_lst (write-line n bmbFrp))
            )
          )
          (close bmbFrp) (setq bmbFrp nil n nil) ; File point crear..
          (setq bmbIP nil)
          (set_tile "bme_file_name" bmbfn)
        )
      )
    )
  )
)

(defun bmb_FlsAs ()
  (setq bmbFns
        (getfiled " BEAM LIST NEW DRAW DRAW "
                  ; default File name
                  ;(strcat cadp7_path "/" bmbFn)
                  bmbFn
                  "dat"  1
  )     )
  (if bmbFns
    (progn
      (setq bmbFn bmbFns bmbIP nil)
      (if ;(and (/= (findfile bmbFn) nil)
               (setq bmbFrp (open bmbFn "w"))
          ;)
        (progn
          (if bmb_lst
            (progn
              (foreach n bmb_lst (write-line n bmbFrp))
            )
          )
          (close bmbFrp) (setq bmbFrp nil n nil) ; File point crear..
          (set_tile "bme_file_name" bmbfn)
          (setq bmbIP nil)
        )
      )
    )
  )
)

(defun bmsf_slst (bma_1)
  ;(princ "\n value=") (princ bma_1)
  ;(princ "    type=") (princ (type bma_1))
  (setq bmb_lsc (atoi bma_1))
  (bmb_lst_set (nth bmb_lsc bmb_lst))
  (princ)
)

(defun bmsf_start ()
  (action_tile "bmb_file_new"       "(bmbFnew)")
  (action_tile "bmb_file_open"      "(bmbFopen)")
  (action_tile "bmb_file_save"      "(bmb_Fls)(setq bmbIP nil)")
  (action_tile "bmb_file_saveas"    "(bmb_FlsAs)")
  (action_tile "bml_list1"          "(bmsf_slst $value)")
  (action_tile "bmb_append"         "(setq bmbIP T) (bmb_applst)")
  (action_tile "bmb_insert"         "(setq bmbIP T) (bmb_inslst)")
  (action_tile "bmb_delete"         "(setq bmbIP T) (bmb_dellst)")
  (action_tile "bmb_run"            "(done_dialog 3)")

 ;lo g_name           sc wid  dep  main Int      cen      ext    stirup int  cen  ext  
hwid hdep wb pl subs sc
 ;## ################ ## #### #### #### ######## ########  ######## #### #### #### #### #### 
#### ## ## #### ##
 ;12 1234567890123456 12  1234 1234  1234 12345678 12345678  12345678 1234  1234 1234 
1234 1234 1234 12 12 1234 12
 ;123456789 123456789  123456789 123456789   123456789 123456789 123456789  123456789 
123456789 123456789 123456789
 ;         1         2         3         4         5         6         7         8    
      ;bmb_autopage
  (action_tile "bmt_autopage"       "(bmbf_autopage $value)")
  (action_tile "bme_loc"            "(bmb_edit $key   1  2 1 $reason $value)")
  (action_tile "bme_name"           "(bmb_edit $key   4 16 1 $reason $value)")
  (action_tile "bmr_type_all"       "(bmb_edit $key  21  2 1 $reason \"1\")")
  (action_tile "bmr_type_two"       "(bmb_edit $key  21  2 1 $reason \"2\")")
  (action_tile "bmr_type_tre"       "(bmb_edit $key  21  2 1 $reason \"3\")")
  (action_tile "bme_main"           "(bmb_edit $key  34  4 1 $reason $value)")
  (action_tile "bme_width"          "(bmb_edit $key  24  4 1 $reason $value)")
  (action_tile "bme_depth"          "(bmb_edit $key  29  4 1 $reason $value)")
  (action_tile "bme_int1"           "(bmb_edit $key  39  2 1 $reason $value)")
  (action_tile "bme_int2"           "(bmb_edit $key  41  2 1 $reason $value)")
  (action_tile "bme_int3"           "(bmb_edit $key  43  2 1 $reason $value)")
  (action_tile "bme_int4"           "(bmb_edit $key  45  2 1 $reason $value)")
  (action_tile "bme_cen1"           "(bmb_edit $key  48  2 1 $reason $value)")
  (action_tile "bme_cen2"           "(bmb_edit $key  50  2 1 $reason $value)")
  (action_tile "bme_cen3"           "(bmb_edit $key  52  2 1 $reason $value)")
  (action_tile "bme_cen4"           "(bmb_edit $key  54  2 1 $reason $value)")
  (action_tile "bme_ext1"           "(bmb_edit $key  57  2 1 $reason $value)")
  (action_tile "bme_ext2"           "(bmb_edit $key  59  2 1 $reason $value)")
  (action_tile "bme_ext3"           "(bmb_edit $key  61  2 1 $reason $value)")
  (action_tile "bme_ext4"           "(bmb_edit $key  63  2 1 $reason $value)")
  (action_tile "bme_stirup"         "(bmb_edit $key  66  4 1 $reason $value)")
  (action_tile "bme_stirup_int"     "(bmb_edit $key  71  4 1 $reason $value)")
  (action_tile "bme_stirup_cen"     "(bmb_edit $key  76  4 1 $reason $value)")
  (action_tile "bme_stirup_ext"     "(bmb_edit $key  81  4 1 $reason $value)")
  (action_tile "bme_steel_wid"      "(bmb_edit $key  86  4 1 $reason $value)")
  (action_tile "bme_steel_dep"      "(bmb_edit $key  91  4 1 $reason $value)")
  (action_tile "bme_steel_wb"       "(bmb_edit $key  96  2 1 $reason $value)")
  (action_tile "bme_steel_pl"       "(bmb_edit $key  99  2 1 $reason $value)")
  (action_tile "bme_supplement_bar" "(bmb_edit $key 102  4 1 $reason $value)")
  (action_tile "bme_quantity"       "(bmb_edit $key 107  2 1 $reason $value)")
  ; (action_tile "bmslider"
  ; dialog tile disable
  ;(if (/= bmvRun_if 3) (bmb_mode_disable))
  (princ)
)

(defun bmb_mode_disable ()
  (mode_tile "bml_list1"  1)
  (mode_tile "bmg_garder" 1)
  (mode_tile "bmb_append" 1)
  (mode_tile "bmb_insert" 1)
  (mode_tile "bmb_delete" 1)
  (mode_tile "bmb_file_save" 1)
  (mode_tile "bmb_file_saveas" 1)
  (mode_tile "bmb_run"    1)
  (princ)
)

(defun bmb_mode_Enable ()
  (mode_tile "bml_list1"  0)
  (mode_tile "bmg_garder" 0)
  (mode_tile "bmb_append" 0)
  (mode_tile "bmb_insert" 0)
  (mode_tile "bmb_delete" 0)
  (mode_tile "bmb_file_save" 0)
  (mode_tile "bmb_file_saveas" 0)
  (mode_tile "bmb_run"    0)
  (princ)
)

(defun bmb_lst_set (bmbclst / ttt1)
  (set_tile "bme_loc"    (ai_strtrim (substr bmbclst 1 2)))
  (set_tile "bme_name"   (ai_strtrim (substr bmbclst 4 16)))
  (setq ttt1             (atoi (substr bmbclst 21 2)))
  (cond ((= ttt1 1) (set_tile "bmr_type_all" "1"))
        ((= ttt1 2) (set_tile "bmr_type_two" "2"))
        (T          (set_tile "bmr_type_tre" "3"))
  )
  (set_tile "bme_main"           (ai_strtrim (substr bmbclst  34  4)))
  (set_tile "bme_width"          (ai_strtrim (substr bmbclst  24  4)))
  (set_tile "bme_depth"          (ai_strtrim (substr bmbclst  29  4)))
  (set_tile "bme_int1"           (ai_strtrim (substr bmbclst  39  2)))
  (set_tile "bme_int2"           (ai_strtrim (substr bmbclst  41  2)))
  (set_tile "bme_int3"           (ai_strtrim (substr bmbclst  43  2)))
  (set_tile "bme_int4"           (ai_strtrim (substr bmbclst  45  2)))
  (set_tile "bme_cen1"           (ai_strtrim (substr bmbclst  48  2)))
  (set_tile "bme_cen2"           (ai_strtrim (substr bmbclst  50  2)))
  (set_tile "bme_cen3"           (ai_strtrim (substr bmbclst  52  2)))
  (set_tile "bme_cen4"           (ai_strtrim (substr bmbclst  54  2)))
  (set_tile "bme_ext1"           (ai_strtrim (substr bmbclst  57  2)))
  (set_tile "bme_ext2"           (ai_strtrim (substr bmbclst  59  2)))
  (set_tile "bme_ext3"           (ai_strtrim (substr bmbclst  61  2)))
  (set_tile "bme_ext4"           (ai_strtrim (substr bmbclst  63  2)))
  (set_tile "bme_stirup"         (ai_strtrim (substr bmbclst  66  4)))
  (set_tile "bme_stirup_int"     (ai_strtrim (substr bmbclst  71  4)))
  (set_tile "bme_stirup_cen"     (ai_strtrim (substr bmbclst  76  4)))
  (set_tile "bme_stirup_ext"     (ai_strtrim (substr bmbclst  81  4)))
  (set_tile "bme_steel_wid"      (ai_strtrim (substr bmbclst  86  4)))
  (set_tile "bme_steel_dep"      (ai_strtrim (substr bmbclst  91  4)))
  (set_tile "bme_steel_wb"       (ai_strtrim (substr bmbclst  96  2)))
  (set_tile "bme_steel_pl"       (ai_strtrim (substr bmbclst  99  2)))
  (set_tile "bme_supplement_bar" (ai_strtrim (substr bmbclst 102  4)))
  (set_tile "bme_quantity"       (ai_strtrim (substr bmbclst 107  2)))
  (princ)
)

(defun bmb_inslst (/ bmb_lstc)
  (setq bmbIP T)
  (setq bmb_lstc nil
        pn       0)
  (if (/= bmb_lsc 0)
    (repeat bmb_lsc
      (setq bmb_lstc (append bmb_lstc (list (nth pn bmb_lst))))
      (setq pn (1+ pn))
    )
  )
  (setq bmb_lstc (append bmb_lstc bmb_lsto))
  (repeat (- (length bmb_lst) pn)
    (setq bmb_lstc (append bmb_lstc (list (nth pn bmb_lst))))
    (setq pn (1+ pn))
  )
  (setq bmb_lst bmb_lstc)
  (bmb_updbox "bml_list1" bmb_lst bmb_lsc)
  (princ)
)

(defun bmb_dellst (/ bmb_lstc)
  (setq bmbIP T)
  (setq bmb_lstc nil
        pn       0)
  (repeat (length bmb_lst)
    (if (/= pn bmb_lsc)
      (progn
        (setq bmb_lstc (append bmb_lstc (list (nth pn bmb_lst))))
      )
    )
    (setq pn (1+ pn))
  )
  (if (= (length bmb_lstc) 0)
    (setq bmb_lstc (append bmb_lstc bmb_lsto))
  )
  (if (= (- (length bmb_lst) 1) bmb_lsc)
    (setq bmb_lsc (- (length bmb_lstc) 1))
  )
  (setq bmb_lst bmb_lstc)
  (bmb_updbox "bml_list1" bmb_lst bmb_lsc)
  (set_tile "bml_list1" (itoa bmb_lsc))
  (set_tile "bml_list1" (itoa bmb_lsc))

  (princ)
)

(defun bmb_applst ()
  ; Append new list
  (setq bmbIP T)
  (setq bmb_lst (append bmb_lst bmb_lsto)
        bmb_lsc (- (length bmb_lst) 1)
  )
  ; update dialog box ....
  (bmb_updbox "bml_list1" bmb_lst bmb_lsc)
  ; reset dialog .........
  (bmb_lst_set (nth bmb_lsc bmb_lst))
  (princ)
)
(defun bmbf_autopage (bma_1)
  (setq bmb_autopage bma_1)
  ;(princ "\n bmb_autopage=")(princ bmb_autopage)(princ (type bmb_autopage))
  (if (= bmb_autopage "0")
    (progn
      ;(setq bmb_autopage "0")
      (mode_tile "bme_loc" 0)
      (setq bmb_alst (cdr bmb_olst))
    ) ; end progn
    (progn
      ;(setq bmb_autopage "1")
      (mode_tile "bme_loc" 1)
      (setq bmb_alst bmb_olst)
    ); end progn
  ); end if.
  (princ)
)

(defun bmb_edit (bma_0
                 bma_1
                 bma_2
                 bma_3
                 bma_4
                 bma_5
                 /
                 bmb_lstc
                 bmb_lstb
                 bmb_lstb0
                 bmb_lstb1
                 bmb_lstb2
                 bmb_lstb3
                )
  ;(princ "\n  \n \n \n \n")
  ;(bmbtest bma_5)

  ;;(if (= bma_4 1)
  ;;  (progn
      (if (/= (ai_strtrim (substr (nth bmb_lsc bmb_lst) bma_1 bma_2))
              (ai_strtrim bma_5)
          )
        (progn
          ;;;; Auto Size locate.....
          ;;;; (princ "size togle=")(princ bmb_autopage)
          (setq bmbIP T)
          (setq bmb_lstc nil
                pn       0)
          (if (/= bmb_lsc 0)
            (repeat bmb_lsc
              (setq bmb_lstc (append bmb_lstc (list (nth pn bmb_lst))))
              (setq pn (1+ pn))
            )
          )
          (setq bmb_lstb0 (nth pn bmb_lst))
          (setq bmb_lstb1 (substr bmb_lstb0 1 (- bma_1 1)))
          (setq bmb_lstb2 bma_5)

          ; space insert roturn...
          (repeat (- bma_2 (strlen bma_5))
            (if (= bma_3 0)
              (setq bmb_lstb2 (strcat bmb_lstb2 " "))
              (setq bmb_lstb2 (strcat " " bmb_lstb2))
          ) )
          (setq bmb_lstb3 (substr bmb_lstb0 (+ bma_1 bma_2)))
          (setq bmb_lstb  (strcat bmb_lstb1 bmb_lstb2 bmb_lstb3))
          (setq bmb_lstc  (append bmb_lstc (list bmb_lstb)))
          (setq pn (1+ pn))
          (repeat (- (length bmb_lst) pn)
            (setq bmb_lstc (append bmb_lstc (list (nth pn bmb_lst))))
            (setq pn (1+ pn))
          )
          (setq bmb_lst bmb_lstc)
          (bmb_updbox "bml_list1" bmb_lst bmb_lsc)
        )
      )
  ;;  )
  ;;)
  (if (= bma_4 1)
    (progn
      (bmb_actnext bma_0)
  ) )
  (princ)
)

(defun c:BEAM_List_Draw()
  (cadpl)
  (print ">> BEAM List Auto Draw")
  (lisp_init)

  (setq bmb_lst '())
;  (setq bmbIP nil)
;  (setq bmbFn nil)
  (setq bmb_lsto (list "  ,                , 3,    ,    ,    ,        ,        ,        ,   
 ,    ,    ,    ,    ,    ,  ,  ,    ,  "))
  (setq bmb_olst (list "bme_loc" "bme_name"
                       ;"bmr_type_all" "bmr_type_two" "bmr_type_tre"
                       "bme_main"   "bme_width" "bme_depth"
                       "bme_int1"   "bme_int2"  "bme_int3"  "bme_int4"
                       "bme_cen1"   "bme_cen2"  "bme_cen3"  "bme_cen4"
                       "bme_ext1"   "bme_ext2"  "bme_ext3"  "bme_ext4"
                       "bme_stirup"
                       "bme_stirup_int"  "bme_stirup_cen" "bme_stirup_ext"
                       "bme_steel_wid"   "bme_steel_dep"
                       "bme_steel_wb"    "bme_steel_pl"
                       "bme_supplement_bar" "bme_quantity"
  )              ); end setq.
        (setq tt_list (subst (cons 7 "HGTXT") (assoc 7 tt_list) tt_list))
        
  (if bmb_autopage
    (setq bmb_alst (cdr bmb_olst))
    (setq bmb_alst bmb_olst)
  ); end if.

  (setvar "cmdecho" 0)                     ; load dialog
  (setq dcl_id (load_dialog "beam.dcl"))   ; new  dialog
  (setq bmvrun_if T)
  (while bmvrun_if

    (if (not (new_dialog "beam_main" dcl_id)) (exit))
    ; beam load start action, default set_tile
    ;(setq bmbFn bmbFns bmbIP nil)
    ;(bmb_mode_Enable)
    ;(bmb_lst_ncre)
    ; list creat
    (setvar "blipmode" 0)
    (bmsf_start)
              ;(setq bmbFn (strcat cadp_path "\\beam.dat") bmbIP nil bmb_lsc 0)
              (setq bmbFn (strcat cadp_path "\\lisp\\beam.dat") bmbIP nil bmb_lsc 0) ; modified by lado
              ; File open ->
              ; read list, first record set.......
              (bmb_Flc)
              ; list box setting.. function call..
              (bmb_updbox "bml_list1" bmb_lst bmb_lsc)
              ; list box current setting..........
              (set_tile "bml_list1" "0")
              ; dialog box enable ................
              ;(bmb_mode_Enable)
              (bmb_lst_set (nth 0 bmb_lst))
                          (set_tile "bme_file_name" bmbFn)
    (if (= bmvRun_if 3)
      (progn
         ; list box setting.. function call..
         (bmb_updbox "bml_list1" bmb_lst bmb_lsc)
         ; list box current setting..........
         (set_tile "bml_list1" "0")
         ; dialog box enable ................
         ;(bmb_mode_Enable)
         (bmb_lst_set (nth 0 bmb_lst))
      )
    )
    (setq bmvRun_if (start_dialog))
    (cond ((= bmvRun_if 3)
           ;;;;;;;;;;;;;;;(test)
           (bmdf_fix)
          )
          (t
            (setq bmvrun_if nil)
          )
    )
  )
  (unload_dialog dcl_id)
  (lisp_reco)
  (princ)
)
(defun bmb_actnext (bma_1 / bmt_1)
  ;(princ "\n value=")(princ bma_1)
  ;(princ "=  type=")(princ (type bma_1))
  (setq bmt_1 (member bma_1 bmb_alst))
  (cond ((= bmt_1 nil) (princ))
        ((= (length bmt_1) 1)
         (mode_tile (car  bmb_alst) 2)
        )
        (t
         (mode_tile (cadr bmt_1) 2)
        )
  )
  (princ)
)
(defun bmb_run  (/ bmb_lstc )
;lo g_name           sc wid  dep  main Int      cen      ext    stirup int  cen  ext  
hwid hdep wb pl subs sc
;## ################ ## #### ####  #### ######## ######## ######## ####  #### #### #### #### 
#### ## ## #### ##
;12 1234567890123456 12 1234 1234 1234 12345678 12345678 12345678 1234 1234 1234 1234 
1234 1234 12 12 1234 12
;123456789 123456789   123456789 123456789  123456789 123456789   123456789 123456789 
123456789 123456789 123456789
;         1         2         3         4         5         6         7         8     
    9        10

  (setq bmb_lstc            (nth bmb_lsc bmb_lst))
  (setq bmve_main           (ai_strtrim (substr bmb_lstc  34  4)))
  (setq bmve_width          (ai_strtrim (substr bmb_lstc  24  4)))
  (setq bmve_depth          (ai_strtrim (substr bmb_lstc  29  4)))
  (setq bmve_int1           (ai_strtrim (substr bmb_lstc  39  2)))
  (setq bmve_int2           (ai_strtrim (substr bmb_lstc  41  2)))
  (setq bmve_int3           (ai_strtrim (substr bmb_lstc  43  2)))
  (setq bmve_int4           (ai_strtrim (substr bmb_lstc  45  2)))
  (setq bmve_cen1           (ai_strtrim (substr bmb_lstc  48  2)))
  (setq bmve_cen2           (ai_strtrim (substr bmb_lstc  50  2)))
  (setq bmve_cen3           (ai_strtrim (substr bmb_lstc  52  2)))
  (setq bmve_cen4           (ai_strtrim (substr bmb_lstc  54  2)))
  (setq bmve_ext1           (ai_strtrim (substr bmb_lstc  57  2)))
  (setq bmve_ext2           (ai_strtrim (substr bmb_lstc  59  2)))
  (setq bmve_ext3           (ai_strtrim (substr bmb_lstc  61  2)))
  (setq bmve_ext4           (ai_strtrim (substr bmb_lstc  63  2)))
  (setq bmve_stirup         (ai_strtrim (substr bmb_lstc  66  4)))
  (setq bmve_stirup_int     (ai_strtrim (substr bmb_lstc  71  4)))
  (setq bmve_stirup_cen     (ai_strtrim (substr bmb_lstc  76  4)))
  (setq bmve_stirup_ext     (ai_strtrim (substr bmb_lstc  81  4)))
  (setq bmve_steel_wid      (ai_strtrim (substr bmb_lstc  86  4)))
  (setq bmve_steel_dep      (ai_strtrim (substr bmb_lstc  91  4)))
  (setq bmve_steel_wb       (ai_strtrim (substr bmb_lstc  96  2)))
  (setq bmve_steel_pl       (ai_strtrim (substr bmb_lstc  99  2)))
  (setq bmve_supplement_bar (ai_strtrim (substr bmb_lstc 102  4)))
  (setq bmve_quantity       (ai_strtrim (substr bmb_lstc 107  2)))
  (princ)
)

(defun bmdf_fixmaxc (/ max_x max_y wfn rd_rec bm_wid bm_dep)
  (setq wfn 0)
  (while (setq rd_rec (nth wfn bmb_lst))
    ; X, Y 값을 치환.
    (setq max_x  (atoi (substr rd_rec  1 1))   ;//; Locate X.
          max_y  (atoi (substr rd_rec  2 1))   ;//; Locate Y.
          bm_wid (atoi (substr rd_rec 24 4))   ;//; girder width
          bm_dep (atoi (substr rd_rec 29 4)))  ;//; girder depth
    ; X열 크기를 비교 한다.
    (if (<= bm_max_x max_x) (setq bm_max_x max_x))
    ; Y열 크기를 비교 한다.
    (if (<= bm_max_y max_y) (setq bm_max_y max_y))
    ; Width 크기를 비교 한다.
    (if (<= bm_widmax bm_wid) (setq bm_widmax bm_wid))
    ; Depth 크기를 비교 한다.
    (if (<= bm_depmax bm_dep) (setq bm_depmax bm_dep))(princ ".")
    ; LOOP증가치 연산.
    (setq wfn (+ wfn 1))
  )
  (princ)
)

(defun bmdf_fix ()
  ; Size Checking... Draw max checking.
  ;(princ "\nDraw max checking")
  ; Beam x 값 초기화.; Beam y 값 초기화.
  (setq bm_max_x  0 bm_max_y 0
        bm_widmax 0 bm_depmax 0
  ); end setq

  (bmdf_fixmaxc)        ;  보의 최대 크기를 연산한다.
                        ;  bmb_lst List변수중 보의크기의 최대값 설정.
  ;(princ "\n>> Draw max X  = ")    (princ bm_max_x)
  ;(princ "\n>> Draw max Y  = ")    (princ bm_max_y)
  ;(princ "\n>> Draw max width = ") (princ bm_widmax)
  ;(princ "\n>> Draw max depth = ") (princ bm_depmax)

  ;  보 리스트 그리는 기능 기본 POINT.
  (setq bm_basept (getpoint "\n기준점: "))
  (if (= bm_basept nil) (setq bm_basept (list 0 0 0))) ; 입력값 검정및 수정.

  ;; Screen size max checking.
  (setq cusc_view (getvar "viewsize"))       ; 현제 화면의 수직크기 설정.
  (setq cusc      (getvar "dimscale"))       ; 현제 수치 SCALE 설정.
  (setq bmb_txsc  (* (getvar "ltscale") 3))  ; 현제의 문자 크기변수 활당.

  ;; 각각 기본 크기설정한다.
  (setq bm_sz0 (* cusc          30)     ; Title TEXT AREA 크기설정.
        bm_sz1 (* cusc          8)      ; TEXT AREA 크기설정.
        bm_sz2 (+ (* bm_depmax  1.195)  ; 보 형태의 수평 크기.
                  (* bm_sz1 5))         ; ........................
        bm_sz3 (* cusc          9)      ; 보의 이름이 쓰여질 공간.
        bm_sz4 (* cusc          30)     ; 양식의 크기
        bm_sz5 (+ (* bm_widmax  9.5)    ; 보 형태의 수평 크기.
                  (* bm_sz1 5))         ; ........................
        bm_sz6 (/ bm_sz5        3.55)   ;
        bm_sz7 (/ bm_sz5        2.95)   ;
        bm_sz8 (/ bm_sz2        3.1)    ;
  )
  ;(princ "\n bm_sz1=")(princ bm_sz1)(princ "   bm_sz2=")(princ bm_sz2)
  ;(princ "   bm_sz3=")(princ bm_sz3)(princ "   bm_sz4=")(princ bm_sz4)
  ;(princ "   bm_sz5=")(princ bm_sz5)(princ "   bm_sz6=")(princ bm_sz6)
  ;(princ "   bm_sz7=")(princ bm_sz7)(princ "   bm_sz8=")(princ bm_sz8)

  ;;//;; Zoom point Cal
  (setq bm_szx    bm_sz5
        bm_szy    (+ (* bm_sz1 3) bm_sz2 bm_sz3)
        bm_minpt  (list (+ bm_sz4 (car bm_basept)) (cadr bm_basept)))
  (setq bm_pt_x (car  bm_minpt)
        bm_pt_y (cadr bm_minpt))

  (setvar "osmode" 0)
  (command "zoom" "w" bm_basept
                      (setq aaa (list  (+ (car bm_minpt) (* bm_szx  bm_max_y))
                                       (+ (cadr bm_minpt) (* bm_szy  bm_max_x))
                      )         )
  ); bm_pxa
  ;(princ "\n bm_sz1=")(princ bm_sz1)(princ "=>")(princ (type bm_sz1))
  ;(princ "\n bm_sz2=")(princ bm_sz2)(princ "=>")(princ (type bm_sz2))
  ;(princ "\n bm_sz3=")(princ bm_sz3)(princ "=>")(princ (type bm_sz3))
  ;(princ "\n bm_sz4=")(princ bm_sz4)(princ "=>")(princ (type bm_sz4))
  ;(princ "\n bm_sz5=")(princ bm_sz5)(princ "=>")(princ (type bm_sz5))
  ;(princ "\n bm_sz6=")(princ bm_sz6)(princ "=>")(princ (type bm_sz6))
  ;(princ "\n bm_sz7=")(princ bm_sz7)(princ "=>")(princ (type bm_sz7))
  ;(princ "\n bm_sz8=")(princ bm_sz8)(princ "=>")(princ (type bm_sz8))

  ; bm_szx    ; bm_szy   ; bm_minpt  ; bm_basept
  ; bm_max_x  ; bm_max_y ; bm_widmax ; bm_depmax

  ; 기본설명부분 처리 부분.
  (setq bm_minpt1 bm_minpt
        bm_minpt2 (polar bm_minpt1 0         (* bm_szx  bm_max_y))
        bm_minpt3 (polar bm_minpt2 (dtr 90)  (* bm_szy  bm_max_x))
        bm_minpt4 (polar bm_minpt1 (dtr 90)  (* bm_szy  bm_max_x))
        bm_minpt5 (polar bm_minpt1 (dtr 180) bm_sz4)
        bm_minpt6 (polar bm_minpt4 (dtr 180) bm_sz4)
  )
  (setlayer "C29")
  (command "line" bm_minpt1 bm_minpt2 bm_minpt3 bm_minpt4
                  bm_minpt1 bm_minpt5 bm_minpt6 bm_minpt4 "")
  ; 임시 변수 활당. BEAM양식 그리기변수.
  (setq bm_minptt1 (polar bm_minpt1 0       bm_szx))
  (setq bm_minptt2 (polar bm_minpt4 (dtr 0) bm_szx))
  (repeat (- bm_max_y 1)
    (command "line" bm_minptt1 bm_minptt2 "")
    (setq bm_minptt1 (polar bm_minptt1 0 bm_szx))
    (setq bm_minptt2 (polar bm_minptt2 0 bm_szx))
  )
  (setq bm_minptt1 bm_minpt5)
  (setq bm_minptt2 bm_minpt2)
  (setlayer "C21")
  (command "text" "m" (bmbf_textmid bm_minptt1 bm_sz1 0 bm_sz4 (dtr 90))
                   bmb_txsc "0" "늑    근")
  (setq bm_minptt0 (polar bm_minptt1 (dtr 90)  bm_sz1))
  (setlayer "C29")
  (command "line" bm_minptt0 (polar bm_minptt2 (dtr 90)  bm_sz1) "")
  (setlayer "C21")
  (command "text" "m" (bmbf_textmid bm_minptt0 bm_sz1 0 bm_sz4 (dtr 90))
                   bmb_txsc "0" "하 부 근")
  (setq bm_minptt0 (polar bm_minptt1 (dtr 90)  (* bm_sz1 2)))
  (setlayer "C29")
  (command "line" bm_minptt0 (polar bm_minptt2 (dtr 90)  (* bm_sz1 2)) "")
  (setlayer "C21")
  (command "text" "m" (bmbf_textmid bm_minptt0 bm_sz1 0 bm_sz4 (dtr 90))
                   bmb_txsc "0" "상 부 근")
  (setq bm_minptt0 (polar bm_minptt1 (dtr 90)  (* bm_sz1 3)))
  (setlayer "C29")
  (command "line" bm_minptt0 (polar bm_minptt2 (dtr 90)  (* bm_sz1 3)) "")
  (setlayer "C21")
  (command "text" "m" (bmbf_textmid bm_minptt0 bm_sz2 0 bm_sz4 (dtr 90))
                   bmb_txsc "0" "형    태")
  (setq bm_minptt0 (polar bm_minptt1 (dtr 90)  (+ (* bm_sz1 3) bm_sz2)))
  (setlayer "C29")
  (command "line" bm_minptt0 (polar  bm_minptt2 (dtr 90)  (+  (* bm_sz1 3) bm_sz2)) 
"")
  (setlayer "C21")
  (command "text" "m" (bmbf_textmid bm_minptt0 bm_sz3 0 bm_sz4 (dtr 90))
                   bmb_txsc "0" "부    호")


  (setq bm_minptt1 (polar bm_minpt5 (dtr 90) bm_szy))
  (setq bm_minptt2 (polar bm_minpt2 (dtr 90) bm_szy))

  (repeat (- bm_max_x 1)
    (setlayer "C29")
    (command "line" bm_minptt1 bm_minptt2 "")
    (setlayer "C21")
    (command "text" "m" (bmbf_textmid bm_minptt1 bm_sz1 0 bm_sz4 (dtr 90))
                     bmb_txsc "0" "늑    근")
    (setq bm_minptt0 (polar bm_minptt1 (dtr 90)  bm_sz1))
    (setlayer "C29")
    (command "line" bm_minptt0 (polar bm_minptt2 (dtr 90) bm_sz1) "")
    (setlayer "C21")
    (command "text" "m" (bmbf_textmid bm_minptt0 bm_sz1 0 bm_sz4 (dtr 90))
                     bmb_txsc "0" "하 부 근")
    (setq bm_minptt0 (polar bm_minptt1 (dtr 90)  (* bm_sz1 2)))
    (setlayer "C29")
    (command "line" bm_minptt0 (polar bm_minptt2 (dtr 90)  (* bm_sz1 2)) "")
    (setlayer "C21")
    (command "text" "m" (bmbf_textmid bm_minptt0 bm_sz1 0 bm_sz4 (dtr 90))
                     bmb_txsc "0" "상 부 근")
    (setq bm_minptt0 (polar bm_minptt1 (dtr 90)  (* bm_sz1 3)))
    (setlayer "C29")
    (command "line" bm_minptt0 (polar bm_minptt2 (dtr 90)  (* bm_sz1 3)) "")
    (setlayer "C21")
    (command "text" "m" (bmbf_textmid bm_minptt0 bm_sz2 0 bm_sz4 (dtr 90))
                     bmb_txsc "0" "형    태")

    (setq bm_minptt0 (polar bm_minptt1 (dtr 90)  (+ (* bm_sz1 3) bm_sz2)))
    (setlayer "C29")
    (command "line" bm_minptt0 (polar bm_minptt2 (dtr 90)  (+ (* bm_sz1  3) bm_sz2)) 
"")
    (setlayer "C21")
    (command "text" "m" (bmbf_textmid bm_minptt0 bm_sz3 0 bm_sz4 (dtr 90))
                     bmb_txsc "0" "부    호")

    (setq bm_minptt1 (polar bm_minptt1 (dtr 90) bm_szy))
    (setq bm_minptt2 (polar bm_minptt2 (dtr 90) bm_szy))
  )
  (bmdf_draw) ; beam list draw........
  (princ)
)

(defun bmdf_draw ()
  (setq bm_maxpt (polar bm_minpt (dtr 90) (* bm_szy bm_max_x)))
  (setq wfn 0)
  (while (setq rd_rec (nth wfn bmb_lst))
    (bmdf_read rd_rec) ; X, Y 값을 치환.
    ; BEAM LIST 기준 위치 계산.
    (setq bm_minpt1
          (list (+ (car  bm_maxpt)
                   (* bm_szx (-
                             bm_lcy
                             1)
                   )
                )
                (- (cadr bm_maxpt)
                   (* bm_szy
                      (- bm_lcx 1)
                   )
                )
    )     )
    ;;;;;;(princ "\n bm_lcx=") (princ bm_lcx)
    ;;;;;;(princ "\n bm_lcy=") (princ bm_lcy)

    ;;;;;;;;;;;(getpoint bm_minpt1)
    ; 그리는 형식을 결정하여 분기 한다.
    (setlayer "C21")
    (command "text" "m" (bmbf_textmid bm_minpt1 bm_sz3 0 bm_sz5 (dtr 270))
                        bmb_txsc "0" (ai_strtrim bm_name))
    (cond ((= bm_qua 3)
           ; Column draw
           (setq bmdp_0 (list (+ (car  bm_minpt1) (* bm_sz6 0.700))
                              (- (cadr bm_minpt1) bm_sz8 bm_sz3)))
           (bmdf_drs_d1 bmdp_0 bm_int1 bm_int2 bm_int3 bm_int4 nil (* cusc 1.75))

           (setq bmdp_1 (list (+ (car  bm_minpt1) (* bm_sz6 0.700))
                              (- (cadr   bm_minpt1) (-  bm_sz3  bm_sz1)  bm_sz2  (/ 
bm_sz1 2.0))))
           (setlayer "C21")
           (command "text" "m" bmdp_1 (* cusc 3) "0" "INT END")

           (setq bmdp_1 (list (+ (car  bm_minpt1) (* bm_sz6 0.700))
                              (- (cadr bm_minpt1) bm_sz3 bm_sz2 (/ bm_sz1 2.0))))

           (command "text" "m" bmdp_1 (* cusc 3) "0"
                               (strcat (rtos (+ bm_int1 bm_int2) 2 0) "-" bm_mainty))

           (setq bmdp_1 (list (+ (car  bm_minpt1) (* bm_sz6 0.700))
                              (- (cadr bm_minpt1) bm_sz3  bm_sz2 bm_sz1 (/  bm_sz1 
2.0))))
           (command "text" "m" bmdp_1 (* cusc 3) "0"
                               (strcat (rtos (+ bm_int3 bm_int4) 2 0) "-" bm_mainty))

           (setq bmdp_1 (list (+ (car  bm_minpt1) (* bm_sz6 0.700))
                              (- (cadr bm_minpt1) bm_sz3  bm_sz2 bm_sz1 bm_sz1  (/ 
bm_sz1 2.0))))
           (command "text" "m" bmdp_1 (* cusc 3) "0"
                               (strcat bm_strty "-@" bm_strint))

           ;bm_strty
           ;bm_strint
           ;bm_strcen
           ;bm_strext (getpoint bmdp_1 "\n Text point ...")

           (setq bmdp_0 (list (+ (car  bm_minpt1) (* bm_sz6 0.700) bm_sz6)
                              (- (cadr bm_minpt1) bm_sz8 bm_sz3)))
           (bmdf_drs_d1 bmdp_0 bm_cen1 bm_cen2 bm_cen3 bm_cen4 nil (* cusc 1.75))

           (setq bmdp_1 (list (+ (car  bm_minpt1) (* bm_sz6 0.700) bm_sz6)
                              (- (cadr   bm_minpt1) (-  bm_sz3  bm_sz1)  bm_sz2  (/ 
bm_sz1 2.0))))
           (setlayer "C21")
           (command "text" "m" bmdp_1 (* cusc 3) "0" "CEN")

           (setq bmdp_1 (list (+ (car  bm_minpt1) (* bm_sz6 0.700) bm_sz6)
                              (- (cadr bm_minpt1) bm_sz3 bm_sz2 (/ bm_sz1 2.0))))
           (command "text" "m" bmdp_1 (* cusc 3) "0"
                               (strcat (rtos (+ bm_cen1 bm_cen2) 2 0) "-" bm_mainty))

           (setq bmdp_1 (list (+ (car  bm_minpt1) (* bm_sz6 0.700) bm_sz6)
                              (- (cadr bm_minpt1) bm_sz3  bm_sz2 bm_sz1 (/  bm_sz1 
2.0))))
           (command "text" "m" bmdp_1 (* cusc 3) "0"
                               (strcat (rtos (+ bm_cen3 bm_cen4) 2 0) "-" bm_mainty))

           (setq bmdp_1 (list (+ (car  bm_minpt1) (* bm_sz6 0.700) bm_sz6)
                              (- (cadr bm_minpt1) bm_sz3  bm_sz2 bm_sz1 bm_sz1  (/ 
bm_sz1 2.0))))
           (command "text"   "m" bmdp_1   (* cusc   3) "0"   (strcat bm_strty   "-@" 
bm_strcen))

           (setq bmdp_0 (list (+ (car  bm_minpt1) (* bm_sz6 0.700) bm_sz6 bm_sz6)
                              (- (cadr bm_minpt1) bm_sz8 bm_sz3)))
           (bmdf_drs_d1 bmdp_0 bm_ext1 bm_ext2 bm_ext3 bm_ext4 T (* cusc 1.75))

           (setq bmdp_1 (list (+ (car  bm_minpt1) (* bm_sz6 0.700) bm_sz6 bm_sz6)
                              (- (cadr   bm_minpt1) (-  bm_sz3  bm_sz1)  bm_sz2  (/ 
bm_sz1 2.0))))
           (setlayer "C21")
           (command "text" "m" bmdp_1 (* cusc 3) "0" "EXT END")
           ; text point. ext     -------------
           ; power list command : + + + + + +
           ;                     --------------
           (setq bmdp_1 (list (+ (car  bm_minpt1) (* bm_sz6 0.700) bm_sz6 bm_sz6)
                              (- (cadr bm_minpt1) bm_sz3 bm_sz2 (/ bm_sz1 2.0))))
           (command "text" "m" bmdp_1 (* cusc 3) "0"
                               (strcat (rtos (+ bm_ext1 bm_ext2) 2 0) "-" bm_mainty))

           (setq bmdp_1 (list (+ (car  bm_minpt1) (* bm_sz6 0.700) bm_sz6 bm_sz6)
                              (- (cadr bm_minpt1) bm_sz3  bm_sz2 bm_sz1 (/  bm_sz1 
2.0))))
           (command "text" "m" bmdp_1 (* cusc 3) "0"
                               (strcat (rtos (+ bm_ext3 bm_ext4) 2 0) "-" bm_mainty))

           (setq bmdp_1 (list (+ (car  bm_minpt1) (* bm_sz6 0.700) bm_sz6 bm_sz6)
                              (- (cadr bm_minpt1) bm_sz3  bm_sz2 bm_sz1 bm_sz1  (/ 
bm_sz1 2.0))))
           (command "text" "m" bmdp_1 (* cusc 3) "0"
                               (strcat bm_strty "-@" bm_strext))
          )
       ((= bm_qua 2)
           ; Column draw point......
           (setq bmdp_0 (list (+ (car  bm_minpt1) (* bm_sz7 0.950) )
                              (- (cadr bm_minpt1) bm_sz8 bm_sz3)))
           (bmdf_drs_d1 bmdp_0 bm_int1 bm_int2 bm_int3 bm_int4 nil (* cusc 3.70))

           (setq bmdp_1 (list (+ (car  bm_minpt1) (* bm_sz7 0.950) )
                              (- (cadr   bm_minpt1) (-  bm_sz3  bm_sz1)  bm_sz2  (/ 
bm_sz1 2.0))))
           (setlayer "C21")
           (command "text" "m" bmdp_1 (* cusc 3) "0" "END")

           (setq bmdp_1 (list (+ (car  bm_minpt1) (* bm_sz7 0.950) )
                              (- (cadr bm_minpt1) bm_sz3 bm_sz2 (/ bm_sz1 2.0))))
           (command "text" "m" bmdp_1 (* cusc 3) "0"
                               (strcat (rtos (+ bm_int1 bm_int2) 2 0) "-" bm_mainty))

           (setq bmdp_1 (list (+ (car  bm_minpt1) (* bm_sz7 0.950) )
                              (- (cadr bm_minpt1) bm_sz3  bm_sz2 bm_sz1 (/  bm_sz1 
2.0))))
           (command "text" "m" bmdp_1 (* cusc 3) "0"
                               (strcat (rtos (+ bm_int3 bm_int4) 2 0) "-" bm_mainty))

           (setq bmdp_1 (list (+ (car  bm_minpt1) (* bm_sz7 0.950) )
                              (- (cadr bm_minpt1) bm_sz3  bm_sz2 bm_sz1 bm_sz1  (/ 
bm_sz1 2.0))))
           (command "text"   "m" bmdp_1   (* cusc   3) "0"   (strcat bm_strty   "-@" 
bm_strint))

           (setq bmdp_0 (list (+ (car  bm_minpt1) (* bm_sz7 0.950) bm_sz7)
                              (- (cadr bm_minpt1) bm_sz8 bm_sz3)))
           (bmdf_drs_d1 bmdp_0 bm_cen1 bm_cen2 bm_cen3 bm_cen4 T (* cusc 3.70))
           
           (setq bmdp_1 (list (+ (car  bm_minpt1) (* bm_sz7 0.950) bm_sz7)
                              (- (cadr   bm_minpt1) (-  bm_sz3  bm_sz1)  bm_sz2  (/ 
bm_sz1 2.0))))
           (setlayer "C21")
           (command "text" "m" bmdp_1 (* cusc 3) "0" "CEN")

           (setq bmdp_1 (list (+ (car  bm_minpt1) (* bm_sz7 0.950) bm_sz7)
                              (- (cadr bm_minpt1) bm_sz3 bm_sz2 (/ bm_sz1 2.0))))
           (command "text" "m" bmdp_1 (* cusc 3) "0"
                               (strcat (rtos (+ bm_cen1 bm_cen2) 2 0) "-" bm_mainty))

           (setq bmdp_1 (list (+ (car  bm_minpt1) (* bm_sz7 0.950) bm_sz7)
                              (- (cadr bm_minpt1) bm_sz3  bm_sz2 bm_sz1 (/  bm_sz1 
2.0))))
           (command "text" "m" bmdp_1 (* cusc 3) "0"
                               (strcat (rtos (+ bm_cen3 bm_cen4) 2 0) "-" bm_mainty))

           (setq bmdp_1 (list (+ (car  bm_minpt1) (* bm_sz7 0.950) bm_sz7)
                              (- (cadr bm_minpt1) bm_sz3  bm_sz2 bm_sz1 bm_sz1  (/ 
bm_sz1 2.0))))
           (command "text"   "m" bmdp_1   (* cusc   3) "0"   (strcat bm_strty   "-@" 
bm_strcen))

          )
          ((= bm_qua 1)
           ; Column draw point......
           (setq bmdp_0 (list (+ (car  bm_minpt1) (* bm_sz6 0.750) bm_sz6)
                                   (- (cadr bm_minpt1) bm_sz8 bm_sz3)))
           (bmdf_drs_d1 bmdp_0 bm_int1 bm_int2 bm_int3 bm_int4 T (* cusc 8.50))
           ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
           ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
           (setq bmdp_1 (list (+ (car  bm_minpt1) (* bm_sz6 0.750) bm_sz6)
                              (- (cadr   bm_minpt1) (-  bm_sz3  bm_sz1)  bm_sz2  (/ 
bm_sz1 2.0))))
           (setlayer "C21")
           (command "text" "m" bmdp_1 (* cusc 3) "0" "ALL")

           (setq bmdp_1 (list (+ (car  bm_minpt1) (* bm_sz6 0.750) bm_sz6)
                              (- (cadr bm_minpt1) bm_sz3 bm_sz2 (/ bm_sz1 2.0))))
           (command "text" "m" bmdp_1 (* cusc 3) "0"
                               (strcat (rtos (+ bm_int1 bm_int2) 2 0) "-" bm_mainty))

           (setq bmdp_1 (list (+ (car  bm_minpt1) (* bm_sz6 0.750) bm_sz6)
                              (- (cadr bm_minpt1) bm_sz3  bm_sz2 bm_sz1 (/  bm_sz1 
2.0))))
           (command "text" "m" bmdp_1 (* cusc 3) "0"
                               (strcat (rtos (+ bm_int3 bm_int4) 2 0) "-" bm_mainty))

           (setq bmdp_1 (list (+ (car  bm_minpt1) (* bm_sz6 0.750) bm_sz6)
                              (- (cadr bm_minpt1) bm_sz3  bm_sz2 bm_sz1 bm_sz1  (/ 
bm_sz1 2.0))))
           (command "text"   "m" bmdp_1   (* cusc   3) "0"   (strcat bm_strty   "-@" 
bm_strint))
          )
    )

    (if (and (/= bm_hbx 0) (/= bm_hby 0) (/= bm_hly 0) (/= bm_hlx 0))
      (progn
        (setq bmdp_1 (list (+ (car  bm_minpt1) (/ bm_sz5 2.0))
                           (- (cadr bm_minpt1) (- bm_sz3 bm_sz1  bm_sz1) bm_sz2 (/ 
bm_sz1 2.0))))
        (setlayer "C21")
        (command "text" "m" bmdp_1 (* cusc 3) "0"
                 (strcat (rtos bm_hbx 2 0) "x"
                         (rtos bm_hby 2 0) "x"
                         (rtos bm_hly 2 0) "x"
                         (rtos bm_hlx 2 0)
                 )
        )
      )
    )
    ;(gc);(mem)
    (setq wfn (+ wfn 1))
  )
  ; bm_maxpt  ; bm_minpt  ; bm_szx  ; bm_szy  ;(repeat bm_max_y)
  ;//; "부    호"  ;//; "형    태"  ;//; "상 부 근"  ;//; "하 부 근"  ;//; "늑    근"
  (princ)
)

(defun bmdf_opt ()
  (princ)
)
(defun bmbf_textmid (bma_1   ;bm_minptt1
                     bma_2   ;bm_sz1
                     bma_3   ;0
                     bma_4   ;bm_sz4
                     bma_5   ;(dtr 90)
                    )
  (polar (polar bma_1 bma_5 (/ bma_2 2.0))
         bma_3 (/ bma_4 2.0)
) )

(defun dtr (a) (* 3.14159265358979323846 (/ a 180.0)))
(defun rtd (a) (/ (* a 180.0) 3.14159265358979323846))

(defun bmdf_read (bma_1)
  (setq bm_lcx   (atoi (substr bma_1   1 1)))  ;//; Locate x.
  (setq bm_lcy   (atoi (substr bma_1   2 1)))  ;//; Locate y.
  (setq bm_name        (substr bma_1   4 16))  ;//; Girder name
  (setq bm_qua   (atoi (substr bma_1  21 2)))  ;//; Girder quantity
  (setq bm_wid   (atoi (substr bma_1  24 4)))  ;//; Girder width
  (setq bm_dep   (atoi (substr bma_1  29 4)))  ;//; Girder depth
  (setq bm_mainty      (substr bma_1  34 4))   ;//; Main bar type
  (setq bm_int1  (atoi (substr bma_1  39 2)))  ;//; Inter up1
  (setq bm_int2  (atoi (substr bma_1  41 2)))  ;//; Inter up2
  (setq bm_int3  (atoi (substr bma_1  43 2)))  ;//; Inter dn1
  (setq bm_int4  (atoi (substr bma_1  45 2)))  ;//; Inter dn2
  (setq bm_cen1  (atoi (substr bma_1  48 2)))  ;//; Center up1
  (setq bm_cen2  (atoi (substr bma_1  50 2)))  ;//; Center up2
  (setq bm_cen3  (atoi (substr bma_1  52 2)))  ;//; Center dn1
  (setq bm_cen4  (atoi (substr bma_1  54 2)))  ;//; Center dn2
  (setq bm_ext1  (atoi (substr bma_1  57 2)))  ;//; Ext up1
  (setq bm_ext2  (atoi (substr bma_1  59 2)))  ;//; Ext up2
  (setq bm_ext3  (atoi (substr bma_1  61 2)))  ;//; Ext dn1
  (setq bm_ext4  (atoi (substr bma_1  63 2)))  ;//; Ext dn2
  (setq bm_strty       (substr bma_1  66 4))   ;//; Stirup bar type
  (setq bm_strint      (substr bma_1  71 4))   ;//; Stirup bar int length
  (setq bm_strcen      (substr bma_1  76 4))   ;//; Stirup bar cen length
  (setq bm_strext      (substr bma_1  81 4))   ;//; Stirup bar ext length
  (setq bm_hbx   (atoi (substr bma_1  86 4)))  ;//; Hsteel width
  (setq bm_hby   (atoi (substr bma_1  91 4)))  ;//; Hsteel depth
  (setq bm_hly   (atoi (substr bma_1  96 2)))  ;//; Hsteel wb
  (setq bm_hlx   (atoi (substr bma_1  99 2)))  ;//; Hsteel pl
  (setq bm_sbar        (substr bma_1 102 4))   ;//; Supplement bar type
  (setq bm_squa  (atoi (substr bma_1 107 2)))  ;//; Supplement bar quantity
  (princ)
)

(defun bmdf_drs_d1 (bmav_p1 bmav_v1 bmav_v2 bmav_v3 bmav_v4 bmav_t4 bmav_v5)
  ;                  bmav_p1
  ; bmdpf_1 +-------+-------+ bmdpf_2
  ;     bmdpf_9 +-------+ bmdpf_10
  ; bmdpf_3 +-+ |       | +-+ bmdpf_8
  ;   bmdpf_4 | |       | | bmdpf_7
  ;           | |       | |
  ;           | |       | |
  ;  bmdpf_12 | +-------+ | bmdpf_11
  ;           +-----------+
  ;   bmdpf_5              bmdpf_6
  (setq bmdpf_1  (list (- (car bmav_p1) (/ bm_wid 2.0) 100)
                       (cadr bmav_p1))
        bmdpf_2  (list (+ (car bmav_p1) (/ bm_wid 2.0) 100)
                       (cadr bmav_p1))
        bmdpf_3  (list (car bmdpf_1)
                       (- (cadr bmdpf_1) 120))
        bmdpf_4  (list (+ (car bmdpf_3) 100)
                       (cadr bmdpf_3))
        bmdpf_5  (list (car bmdpf_4)
                       (- (cadr bmdpf_4) (- bm_dep 120)))
        bmdpf_6  (list (+ (car bmdpf_5) bm_wid)
                       (cadr bmdpf_5))
        bmdpf_7  (list (car bmdpf_6)
                       (+ (cadr bmdpf_6) (- bm_dep 120)))
        bmdpf_8  (list (+ (car bmdpf_7) 100)
                       (cadr bmdpf_7))
        bmdpf_9  (list (- (car bmav_p1) (- (/ bm_wid 2.0) 30))
                       (- (cadr bmav_p1) 30))
        bmdpf_10 (list (+ (car bmav_p1) (- (/ bm_wid 2.0) 30))
                       (- (cadr bmav_p1) 30))
        bmdpf_11 (list (car bmdpf_10)
                       (- (cadr bmdpf_10) (- bm_dep 60)))
        bmdpf_12 (list (- (car bmdpf_11)  (- bm_wid 60))
                       (cadr bmdpf_11))

        bmdpf_13 (list (- (car bmav_p1)  (/ bm_wid 2.0))
                       (+ (cadr bmav_p1) (* cusc 1.666666666)))
        bmdpf_14 (list (car bmdpf_13) (+ (cadr bmdpf_13) (* cusc 5.0)))

        bmdpf_15 (list (+ (car bmav_p1)  (/ bm_wid 2.0))
                       (+ (cadr bmav_p1) (* cusc 1.666666666)))
        bmdpf_16 (list (car bmdpf_15) (+ (cadr bmdpf_15) (* cusc 5.0)))

        bmdpf_17 (list (- (car bmdpf_14) (* cusc 1.666666666))
                       (cadr bmdpf_14))
        bmdpf_18 (list (+ (car bmdpf_16) (* cusc 1.666666666))
                       (cadr bmdpf_16))

        bmdpf_19 (list (car bmdpf_14) (+ (cadr bmdpf_14) (* cusc 1.666666666)))
        bmdpf_20 (list (car bmdpf_16) (+ (cadr bmdpf_16) (* cusc 1.666666666)))
        bmdpf_21 (list (+ (car  bmdpf_19) (/ bm_wid 2.0))  (+ (cadr bmdpf_19)  (/ cusc 
1.5)))

        bmdpf_22 (list (+ (car bmdpf_2) bmav_v5) (cadr bmdpf_2))
        bmdpf_23 (list (car bmdpf_22) (- (cadr bmdpf_22) bm_dep))
        bmdpf_24 (list (+ (car bmdpf_22) (* cusc 5.0)) (cadr bmdpf_22))
        bmdpf_25 (list (+ (car bmdpf_23) (* cusc 5.0)) (cadr bmdpf_23))
        bmdpf_26 (list (car bmdpf_24) (+ (cadr bmdpf_24) (* cusc 1.666666666)))
        bmdpf_27 (list (+ (car bmdpf_24) (* cusc 1.666666666)) (cadr bmdpf_24))
        bmdpf_28 (list (car bmdpf_25) (- (cadr bmdpf_25) (* cusc 1.666666666)))
        bmdpf_29 (list (+ (car bmdpf_25) (* cusc 1.666666666)) (cadr bmdpf_25))
        bmdpf_30 (list (- (car bmdpf_24)  (/ cusc 1.5))
                       (- (cadr bmdpf_24) (/ bm_dep 2.0)))
  )

  ; finish line layer group
  (setlayer "C12")
  (command "line" bmdpf_1 bmdpf_2 ""
           "line" bmdpf_3 bmdpf_4 bmdpf_5 bmdpf_6 bmdpf_7 bmdpf_8 "")

  ;    col line layer group
  (setlayer "C02")
  (command "line" bmdpf_9 bmdpf_10 bmdpf_11 bmdpf_12 "C")

  ;                          bmdpf_21
  ;         bmdpf_19 +       +       + bmdpf_20
  ;                  |               |
  ;     bmdpf_17 +---+---------------+---+ bmdpf_18
  ;                  | bmdpf_14      | bmdpf_16
  ;                  |               |
  ;         bmdpf_13 +               + bmdpf_15
  ;                          + bmav_p1
  ;
  ;
  ;                                  bmdpf_26
  ;                                  +
  ;          bmdpf_22       bmdpf_24 |    bmdpf_27
  ;                  +---------------+---+
  ;                                  |
  ;                                  |
  ;          bmdpf_23       bmdpf_25 |
  ;                  +---------------+---+ bmdpf_29
  ;                                  |
  ;                                  +
  ;                                  bmdpf_28
  ;    dim line layer group
  (setlayer "C21")
  (command "line" bmdpf_13 bmdpf_19 ""
           "line" bmdpf_15 bmdpf_20 ""
           "line" bmdpf_17 bmdpf_18 "")

  (command "circle" bmdpf_14 (* cusc 0.433333)
           "circle" bmdpf_16 (* cusc 0.433333)
  )
  (command "text" "c" bmdpf_21 (* cusc 3) "0" (rtos bm_wid 2 0))

  (if (= bmav_t4 T)
    (progn
      (command "line" bmdpf_22 bmdpf_27 ""
               "line" bmdpf_23 bmdpf_29 ""
               "line" bmdpf_26 bmdpf_28 ""
               "circle" bmdpf_24 (* cusc 0.433333)
               "circle" bmdpf_25 (* cusc 0.433333)
      )
      (command "text" "c" bmdpf_30 (* cusc 3) "90" (rtos bm_dep 2 0))
  ) )
  (setlayer "C02")
  ; bmav_v1
  (if (/= bmav_v1 0)
    (command "circle" (list (+ (car bmdpf_9) 20) (- (cadr bmdpf_9) 20)) "13"
             "array" "l" "" "r" "1" bmav_v1 (/ (- bm_wid 100.0) (- bmav_v1 1))))
  (if (/= bmav_v2 0)
    (command "circle" (list (+ (car bmdpf_9) 20) (- (cadr bmdpf_9) 90)) "13"
             "array" "l" "" "r" "1" bmav_v2 (/ (- bm_wid 100.0) (- bmav_v2 1))))
  (if (/= bmav_v3 0)
    (command "circle" (list (+ (car bmdpf_12) 20) (+ (cadr bmdpf_12) 90)) "13"
             "array" "l" "" "r" "1" bmav_v3 (/ (- bm_wid 100.0) (- bmav_v3 1))))
  (if (/= bmav_v4 0)
    (command "circle" (list (+ (car bmdpf_12) 20) (+ (cadr bmdpf_12) 20)) "13"
             "array" "l" "" "r" "1" bmav_v4 (/ (- bm_wid 100.0) (- bmav_v4 1))))
  ; 보조대근:
  (if (and bm_sbar (/= bm_squa 0))
    ; bm_sbar
    ; bm_squa
    (progn
      (setlayer "C02")
      ;(princ "\n Yes") (princ "\n bm_squa:") (princ bm_squa)
      (command "pdmode" "3")
      (command "pdsize" "16")
      (cond ((= bm_squa 1)
             (command "point" (list (- (car bmav_p1)  (- (/ bm_wid 2.0) 30 25))
                                    (- (cadr bmav_p1) (/ bm_dep 2.0) 30)))
            )
            ((= bm_squa 2)
             (command "point" (list (- (car bmav_p1)  (- (/ bm_wid 2.0) 30 25))
                                    (- (cadr bmav_p1) (/ (- bm_dep 60) 2.0) 30)))

             (command "point" (list (+ (car bmav_p1)  (- (/ bm_wid 2) 30 25))
                                    (- (cadr bmav_p1) (/ (- bm_dep 60) 2.0) 30)))
            )
            ((= bm_squa 3)
             (command "point" (list (- (car bmav_p1)  (- (/ bm_wid 2) 30 25))
                                    (- (cadr bmav_p1) (/ (- bm_dep 60) 3.0) 30)))

             (command "point" (list (- (car bmav_p1)  (- (/ bm_wid 2) 30 25))
                                    (- (cadr  bmav_p1) (*  (/ (-  bm_dep 60)  3.0) 2) 
30)))

             (command "point" (list (+ (car bmav_p1)  (- (/ bm_wid 2) 30 25))
                                    (- (cadr  bmav_p1) (*  (/ (-  bm_dep 60)  3.0) 2) 
30)))
            )
            ((= bm_squa 4)
             (command "point" (list (- (car bmav_p1)  (- (/ bm_wid 2) 30 25))
                                    (- (cadr bmav_p1) (/ (- bm_dep 60) 3.0) 30)))

             (command "point" (list (+ (car bmav_p1)  (- (/ bm_wid 2) 30 25))
                                    (- (cadr bmav_p1) (/ (- bm_dep 60) 3.0) 30)))

             (command "point" (list (- (car bmav_p1)  (- (/ bm_wid 2) 30 25))
                                    (- (cadr bmav_p1) (* (/ (- bm_dep 60) 3) 2) 30)))

             (command "point" (list (+ (car bmav_p1)  (- (/ bm_wid 2) 30 25))
                                    (- (cadr  bmav_p1) (*  (/ (-  bm_dep 60)  3.0) 2) 
30)))
            )
            ((= bm_squa 5)
             (command "point" (list (- (car bmav_p1)  (- (/ bm_wid 2) 30 25))
                                    (- (cadr bmav_p1) (/ (- bm_dep 60) 4) 30)))
             (command "point" (list (- (car bmav_p1)  (- (/ bm_wid 2) 30 25))
                                    (- (cadr  bmav_p1) (*  (/ (-  bm_dep 60)  4.0) 2) 
30)))

             (command "point" (list (+ (car bmav_p1)  (- (/ bm_wid 2) 30 25))
                                    (- (cadr  bmav_p1) (*  (/ (-  bm_dep 60)  4.0) 2) 
30)))

             (command "point" (list (- (car bmav_p1)  (- (/ bm_wid 2) 30 25))
                                    (- (cadr  bmav_p1) (*  (/ (-  bm_dep 60)  4.0) 3) 
30)))

             (command "point" (list (+ (car bmav_p1)  (- (/ bm_wid 2) 30 25))
                                    (- (cadr  bmav_p1) (*  (/ (-  bm_dep 60)  4.0) 3) 
30)))
            )
            ((= bm_squa 6)
             (command "point" (list (- (car bmav_p1)  (- (/ bm_wid 2) 30 25))
                                    (- (cadr bmav_p1) (/ (- bm_dep 60) 4.0) 30)))

             (command "point" (list (+ (car bmav_p1)  (- (/ bm_wid 2) 30 25))
                                    (- (cadr bmav_p1) (/ (- bm_dep 60) 4.0) 30)))

             (command "point" (list (- (car bmav_p1)  (- (/ bm_wid 2) 30 25))
                                    (- (cadr  bmav_p1) (*  (/ (-  bm_dep 60)  4.0) 2) 
30)))

             (command "point" (list (+ (car bmav_p1)  (- (/ bm_wid 2) 30 25))
                                    (- (cadr  bmav_p1) (*  (/ (-  bm_dep 60)  4.0) 2) 
30)))

             (command "point" (list (- (car bmav_p1)  (- (/ bm_wid 2) 30 25))
                                    (- (cadr  bmav_p1) (*  (/ (-  bm_dep 60)  4.0) 3) 
30)))

             (command "point" (list (+ (car bmav_p1)  (- (/ bm_wid 2) 30 25))
                                    (- (cadr  bmav_p1) (*  (/ (-  bm_dep 60)  4.0) 3) 
30)))
            )
      )
      ; TEXT output
      (setlayer "C21")
      (command "text" "m" (list (car bmav_p1) (- (cadr bmav_p1) bm_dep (* cusc 5)))
                      (* cusc 3)
                      "0"
                      (strcat (rtos bm_squa 2 0) "-" (ai_strtrim bm_sbar))
      )
    )
  )
  ;;;;;;;;;;;;;;;;;;;;;
  ;; Steel bar draw. ;;
  ;;;;;;;;;;;;;;;;;;;;;
  ;//; Hsteel width    bm_hbx
  ;//; Hsteel depth    bm_hby
  ;//; Hsteel wb       bm_hly
  ;//; Hsteel pl       bm_hlx
  ; bmdps_1 +---------------+ bmdps_2
  ;bmdps_12 +------+ +------+ bmdps_3
  ;       bmdps_11 | | bmdps_4
  ;                | |
  ;                | |
  ;       bmdps_10 | | bmdps_5
  ; bmdps_9 +------+ +------+ bmdps_6
  ; bmdps_8 +---------------+ bmdps_7
  ;
  (if (and (/= bm_hbx 0) (/= bm_hby 0) (/= bm_hly 0) (/= bm_hlx 0))
    (progn
      (setq bmdps_1  (list (- (car bmav_p1) (/ bm_hbx 2.0)) (- (cadr bmav_p1) 120))
            bmdps_2  (polar bmdps_1  (dtr   0) bm_hbx)
            bmdps_3  (polar bmdps_2  (dtr 270) bm_hly)
            bmdps_4  (polar bmdps_3  (dtr 180) (- (/ bm_hbx 2.0) (/ bm_hlx 2.0)))
            bmdps_5  (polar bmdps_4  (dtr 270) (- bm_hby bm_hly bm_hly))
            bmdps_6  (polar bmdps_5  (dtr   0) (- (/ bm_hbx 2.0) (/ bm_hlx 2.0)))
            bmdps_7  (polar bmdps_6  (dtr 270) bm_hly)
            bmdps_8  (polar bmdps_7  (dtr 180) bm_hbx)
            bmdps_9  (polar bmdps_8  (dtr  90) bm_hly)
            bmdps_10 (polar bmdps_9  (dtr   0) (- (/ bm_hbx 2.0) (/ bm_hlx 2.0)))
            bmdps_11 (polar bmdps_10 (dtr  90) (- bm_hby bm_hly bm_hly))
            bmdps_12 (polar bmdps_11 (dtr 180) (- (/ bm_hbx 2.0) (/ bm_hlx 2.0)))
      )
      (setlayer "C02")
      (command "pline" bmdps_1 bmdps_2 bmdps_3 bmdps_4  bmdps_5  bmdps_6
                       bmdps_7 bmdps_8 bmdps_9 bmdps_10 bmdps_11 bmdps_12 "c")
    )
  )
  (princ)
)
