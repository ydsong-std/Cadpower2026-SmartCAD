
(defun sld_image_r (sld_key sld_name / x y)
   (setq x (dimx_tile sld_key) y (dimy_tile sld_key))
   (start_image sld_key)
   (if (= sld_key "logo")
    (fill_image 0 0 x y 7)
    (fill_image 0 0 x y 0)
   )
   (slide_image 0 0 (fix (* x 1.3)) y sld_name)
   (end_image)
)
(defun sld_image_c (sld_key sld_name / x y)
   (setq x (dimx_tile sld_key) y (dimy_tile sld_key))
   (start_image sld_key)
   (if (= sld_key "logo")
    (fill_image 0 0 x y 7)
    (fill_image 0 0 x y 0)
   )
   (slide_image  0 0 (fix (* x 1.3)) y sld_name)
   (vector_image 2 2 (- x 3) 2 1)
   (vector_image 1 1 (- x 2) 1 1)
   (vector_image 0 0 (- x 1) 0 1)

   (vector_image 2 2 2 (- y 3) 1)
   (vector_image 1 1 1 (- y 2) 1)
   (vector_image 0 0 0 (- y 1) 1)

   (vector_image 2 (- y 3) (- x 3) (- y 3) 1)
   (vector_image 1 (- y 2) (- x 2) (- y 2) 1)
   (vector_image 0 (- y 1) (- x 1) (- y 1) 1)

   (vector_image (- x 3) 1 (- x 3) (- y 3) 1)
   (vector_image (- x 2) 1 (- x 2) (- y 2) 1)
   (vector_image (- x 1) 0 (- x 1) (- y 1) 1)
   (end_image)
)
;;=========================================
;; COLUMN.LSP; COLUMN Auto_Drawing program.
;;=========================================
;------------------------------------------
  ;Lo Column Name      T Wid- Dep- Main  Steel   HOOP HopH HopY HY   HX   WB PL Subc Sc
  ;12 1234567890123456 1 1234 1234 1234 12121212 1234 1234 1234 1234 1234 12 12 1,12,12
  ;123456789012345678901234567890123456789012345678901234567890123456789012345678901234
  ;         1         2         3         4         5         6         7         8
(defun cmbFnew (/ cmbFns)
  ; File name if = nil
  (if (= cmbFn nil)
    (progn
      ; Temp File name save..
      (setq cmbFns
            (getfiled " COLUMN LIST NEW DRAW "
                      "column"
                      "dat"  1
      )     )
      (if cmbFns
        (progn
          (setq cmbFn cmbFns cmbIP nil)
;          (cmb_mode_Enable)
          (cmb_lst_ncre)
          ; list creat
      ) )
    )
    (progn
      ; input roturn check value.
      (if (= cmbIP T)
        (progn
          (if (not (new_dialog "clmn" dcl_id)) (exit))
          (action_tile "cmm_save"    "(done_dialog 1)")
          (action_tile "cmm_discard" "(done_dialog 2)")
          (action_tile "cmm_cancel"  "(done_dialog 3)")
          (setq run_if (start_dialog))
      ) )
      ; save + value delete.
      (if (or (= run_if 1) (= run_if 2) (/= cmbIP T))
        (progn ; start progn
          ; File save roturn
          (if (= run_if 1)
            (progn
              (cmb_Fls)         ; save sub function call.
              (setq cmbIP nil)  ; input value nil setting
            )
          )
          ; Value reinit .
          ;;;;;;;;(princ "\n reinit ")
          ; modify ....          ; modify ....

          ; File name input.
          (setq cmbFns
                (getfiled " COLUMN LIST NEW DRAW "
                          cmbFn
                          "dat" 1
          )     )
          (if cmbFns
            (progn
              (setq cmbFn cmbFns cmbIP nil)
              (cmb_lst_ncre)
              ; list creat
            )
          ); end if
        ); end progn
      ); end if
    ); end progn
  )
  (if cmbfn (set_tile "cme_file_name" cmbfn))
  (princ)
)
(defun cmb_lst_ncre ()
  (setq cmb_lst cmb_lsto cmb_lsc 0)
  (cmb_updbox "cml_list1" cmb_lst cmb_lsc)
  (cmb_lst_set (car cmb_lst))
  (princ)
)
(defun cmbFopen ()
  ; File name if = nil
  (if (= cmbFn nil)
    (progn
      ;  temp File name save..
      (setq cmbFns
            (getfiled " COLUMN LIST OPEN DRAW NAME "
                      "column"
                      "dat" 0
      )     )
      ; File name input ok.
      (if (and cmbFns (findfile cmbFns))
        (progn
          ; File open load dialog new init........
          ; modify ...............................
          (setq cmbFn cmbFns)
          (if (and cmbFns (findfile cmbFn))
            (progn
              ; File open load dialog new init....
              ; modify ...........................
              (setq cmbFn cmbFns cmbIP nil cmb_lsc 0)
              ; File open ->
              ; read list, first record set.......
              (cmb_Flc)
              ; list box setting.. function call..
              (cmb_updbox "cml_list1" cmb_lst cmb_lsc)
              ; list box current setting..........
              (set_tile "cml_list1" "0")
              ; dialog box enable ................
              ;(cmb_mode_enable)
              (cmb_lst_set (nth 0 cmb_lst))
            )
          ); end if
        )
      )
    )
    (progn
      ; input roturn check value.
      (if (= cmbIP T)
        (progn
          (if (not (new_dialog "clmn_newmod" dcl_id)) (exit))
          (action_tile "cmm_save"    "(done_dialog 1)")
          (action_tile "cmm_discard" "(done_dialog 2)")
          (action_tile "cmm_cancel"  "(done_dialog 3)")
          (setq run_if (start_dialog))
      ) )
      ; save + value delete.
      (if (or (= run_if 1) (= run_if 2) (/= cmbIP T))
        (progn ; start progn
          ; File save roturn
          (if (= run_if 1)
            (progn
              (cmb_Fls)         ; save sub function call.
              (setq cmbIP nil)  ; input value nil setting
            )
          )
          ; Value reinit .
          ;;;;;;;;(princ "\n reinit ")
          ; modify ....          ; modify ....

          ; File name input.
          (setq cmbFns
                (getfiled " COLUMN LIST OPEN DRAW NAME "
                          cmbFn
                          "dat" 2
          )     )
          (if (and cmbFns (findfile cmbFn))
            (progn
              ; File open load dialog new init....
              ; modify .....
              (setq cmbFn cmbFns cmbIP nil cmb_lsc 0)
              ; File open -> read list, first record set.
              (cmb_Flc)
              ; list box setting.. function call..
              (cmb_updbox "cml_list1" cmb_lst cmb_lsc)
              ; list box current setting..........
              (set_tile "cml_list1" "0")
              ; dialog box enable ................
              ;(cmb_mode_enable)
              (cmb_lst_set (nth 0 cmb_lst))
            )
          ); end if
        ); end progn
      ); end if
    ); end progn
  )
  (if cmbfn (set_tile "cme_file_name" cmbfn))
  (princ)
)
(defun cmb_updbox (listkey1 listval1 listloc1)
  (start_list listkey1)
  (mapcar 'add_list listval1)
  (end_list)
  (if listloc1 (set_tile listkey1 (itoa listloc1)))
)
(defun cmb_Flc () ; column File open list creat....
  (setq cmb_lst '())
  (if (and (/= (findfile cmbFn) nil)
           (setq cmbFrp (open cmbFn "r"))
      )
    (progn
      ; Set cmbFrp <- File record point <- File description
      (while (setq cmbFlr (read-line cmbFrp))
        ; list attach
        ;(cond ((= (strlen cmbFlr) 108)
        ;       ;(princ "\n File Convert 7.0 ") (princ cmbFlr)
        ;      )
        ;      ((= (strlen cmbFlr) 62)
        ;       ;(princ "\n File Convert 7.0 ") (princ cmbFlr)
        ;      )
        ;      (t; File load skip
        ;       ;(princ "\n File Convert no. ") (princ cmbFlr)
        ;      )
        ;)
        (setq cmb_lst (append cmb_lst (list cmbFlr)))
      )
      (close cmbFrp) (setq cmbFrp nil) ; File point crear..
  ) )
)

(defun cmb_Fls (/ cmbFns)
  (setq cmbFns
        (getfiled " COLUMN LIST NEW DRAW DRAW "
                  cmbFn
                  "dat"  1
  )     )
  (if cmbFns
    (progn
      ; (setq cmbFn cmbFns cmbIP nil)
      (if ;(and (/= (findfile cmbFn) nil)
               (setq cmbFrp (open cmbFns "w"))
          ;)
        (progn
          (if cmb_lst
            (progn
              (foreach n cmb_lst (write-line n cmbFrp))
            )
          )
          (close cmbFrp) (setq cmbFrp nil n nil)
          (setq cmbIP nil)
          (set_tile "cme_file_name" cmbfn)
        )
      )
    )
  )
)

(defun cmb_FlsAs ()
  (setq cmbFns
        (getfiled " COLUMN LIST NEW DRAW DRAW "
                  cmbFn
                  "dat"  1
  )     )
  (if cmbFns
    (progn
      (setq cmbFn cmbFns cmbIP nil)
      (if ;(and (/= (findfile cmbFn) nil)
               (setq cmbFrp (open cmbFn "w"))
          ;)
        (progn
          (if cmb_lst
            (progn
              (foreach n cmb_lst (write-line n cmbFrp))
            )
          )
          (close cmbFrp) (setq cmbFrp nil n nil)
          (set_tile "cme_file_name" cmbfn)
          (setq cmbIP nil)
        )
      )
    )
  )
)

(defun cmsf_slst (cma_1)
  (setq cmb_lsc (atoi cma_1))
  (cmb_lst_set (nth cmb_lsc cmb_lst))
  (princ)
)

(defun cmsf_start ()
  ;Lo Column Name      T Wid- Dep- Main  Steel   HOOP HopH HopY HY   HX   WB PL Subc Sc
  ;12 1234567890123456 1 1234 1234 1234 12121212 1234 1234 1234 1234 1234 12 12 1234 12
  ;123456789012345678901234567890123456789012345678901234567890123456789012345678901234
  ;         1         2         3         4         5         6         7

  (action_tile "cmb_file_new"       "(cmbFnew)")
  (action_tile "cmb_file_open"      "(cmbFopen)")
  (action_tile "cmb_file_save"      "(cmb_Fls)(setq cmbIP nil)")
  (action_tile "cmb_file_saveas"    "(cmb_FlsAs)")
  (action_tile "cml_list1"          "(cmsf_slst $value)")
  (action_tile "cmb_append"         "(setq cmbIP T) (cmb_applst)")
  (action_tile "cmb_insert"         "(setq cmbIP T) (cmb_inslst)")
  (action_tile "cmb_delete"         "(setq cmbIP T) (cmb_dellst)")
  (action_tile "cmb_run"            "(done_dialog 3)")

  (action_tile "cme_loc"             "(cmb_edit $key   1  2 1 $reason $value)")
  (action_tile "cme_cname"           "(cmb_edit $key   4 16 1 $reason $value)")
 (action_tile "cmr_type_rectangular" "(cmb_edit $key  21 1 1 $reason \"R\")")
  (action_tile "cmr_type_polar"      "(cmb_edit $key  21 1 1 $reason \"P\")")
  (action_tile "cme_main"            "(cmb_edit $key  33  4 1 $reason $value)")
  (action_tile "cme_wid"             "(cmb_edit $key  23  4 1 $reason $value)")
  (action_tile "cme_dep"             "(cmb_edit $key  28  4 1 $reason $value)")
  (action_tile "cme_cst1"            "(cmb_edit $key  38  2 1 $reason $value)")
  (action_tile "cme_cst2"            "(cmb_edit $key  40  2 1 $reason $value)")
  (action_tile "cme_cst3"            "(cmb_edit $key  42  2 1 $reason $value)")
  (action_tile "cme_cst4"            "(cmb_edit $key  44  2 1 $reason $value)")
  (action_tile "cme_hoop"            "(cmb_edit $key  47  4 1 $reason $value)")
  (action_tile "cme_hoph"            "(cmb_edit $key  52  4 1 $reason $value)")
  (action_tile "cme_hopv"            "(cmb_edit $key  57  4 1 $reason $value)")
  (action_tile "cme_hwid"            "(cmb_edit $key  62  4 1 $reason $value)")
  (action_tile "cme_hdep"            "(cmb_edit $key  67  4 1 $reason $value)")
  (action_tile "cme_hwb"             "(cmb_edit $key  72  2 1 $reason $value)")
  (action_tile "cme_hpl"             "(cmb_edit $key  75  2 1 $reason $value)")
  
  ;;;(action_tile "cmim_subs0"         "(cmb_editn $key  78  1 1 $reason t \"c0\")")
  ;;;(action_tile "cmim_subs1"         "(cmb_edits $key  80  1 1 $reason T \"c1\")")
  ;;;(action_tile "cmim_subs2"         "(cmb_edits $key  81  1 1 $reason T \"c2\")")
  (action_tile "cmim_subs0" "(cmb_editn $key  78  1 1 $reason t \"cadp6(pk_coll0)\")")
  (action_tile "cmim_subs1" "(cmb_edits $key  80  1 1 $reason T \"cadp6(pk_coll1)\")")
  (action_tile "cmim_subs2" "(cmb_edits $key  81  1 1 $reason T \"cadp6(pk_coll2)\")")
  
  (action_tile "cmr_shor0"         "(cmb_edit $key  83  1 1 $reason \" \")")
  (action_tile "cmr_shor1"         "(cmb_edit $key  83  1 1 $reason \"1\")")
  (action_tile "cmr_shor2"         "(cmb_edit $key  83  1 1 $reason \"2\")")
  (action_tile "cmr_sver0"         "(cmb_edit $key  84  1 1 $reason \" \")")
  (action_tile "cmr_sver1"         "(cmb_edit $key  84  1 1 $reason \"1\")")
  (action_tile "cmr_sver2"         "(cmb_edit $key  84  1 1 $reason \"2\")")

  (sld_image_r "cmim_subs0" "cadp6(pk_coll0)")
  (sld_image_r "cmim_subs1" "cadp6(pk_coll1)")
  (sld_image_r "cmim_subs2" "cadp6(pk_coll2)")
  
  ;(if (/= cmvRun_if 3) (cmb_mode_disable)); dialog tile disable
  (princ)
)

(defun cmb_mode_disable ()
  (mode_tile "cml_list1"  1)
  (mode_tile "cmg_column" 1)
  (mode_tile "cmb_append" 1)
  (mode_tile "cmb_insert" 1)
  (mode_tile "cmb_delete" 1)
  (mode_tile "cmb_file_save" 1)
  (mode_tile "cmb_file_saveas" 1)
  (mode_tile "cmb_run"    1)
  (princ)
)

(defun cmb_mode_Enable ()
  (mode_tile "cml_list1"  0)
  (mode_tile "cmg_column" 0)
  (mode_tile "cmb_append" 0)
  (mode_tile "cmb_insert" 0)
  (mode_tile "cmb_delete" 0)
  (mode_tile "cmb_file_save" 0)
  (mode_tile "cmb_file_saveas" 0)
  (mode_tile "cmb_run"    0)
  (princ)
)

(defun cmb_lst_set (cmbclst / ttt1 ttt2)
  (set_tile "cme_loc"     (ai_strtrim (substr cmbclst 1 2)))
  (set_tile "cme_cname"   (ai_strtrim (substr cmbclst 4 16)))
  (setq ttt1                    (atoi (substr cmbclst 21 2)))
  (cond ((= ttt1 1) (set_tile "cmr_type_rectangular" "1"))
        (T          (set_tile "cmr_type_polar" "1"))
  )
  (set_tile "cme_main"           (ai_strtrim (substr cmbclst  33  4)))
  (set_tile "cme_wid"            (ai_strtrim (substr cmbclst  23  4)))
  (set_tile "cme_dep"            (ai_strtrim (substr cmbclst  28  4)))
  (set_tile "cme_cst1"           (ai_strtrim (substr cmbclst  38  2)))
  (set_tile "cme_cst2"           (ai_strtrim (substr cmbclst  40  2)))
  (set_tile "cme_cst3"           (ai_strtrim (substr cmbclst  42  2)))
  (set_tile "cme_cst4"           (ai_strtrim (substr cmbclst  44  2)))
  (set_tile "cme_hoop"           (ai_strtrim (substr cmbclst  47  4)))
  (set_tile "cme_hoph"           (ai_strtrim (substr cmbclst  52  4)))
  (set_tile "cme_hopv"           (ai_strtrim (substr cmbclst  57  4)))
  (set_tile "cme_hwid"           (ai_strtrim (substr cmbclst  62  4)))
  (set_tile "cme_hdep"           (ai_strtrim (substr cmbclst  67  4)))
  (set_tile "cme_hwb"            (ai_strtrim (substr cmbclst  72  2)))
  (set_tile "cme_hpl"            (ai_strtrim (substr cmbclst  75  2)))

  (if (= (substr cmbclst  78  1) "N")
    (sld_image_c "cmim_subs0" "cadp6(pk_coll0)")
    (sld_image_r "cmim_subs0" "cadp6(pk_coll0)")
  )
  (if (= (substr cmbclst  80  1) "1")
    (sld_image_c "cmim_subs1" "cadp6(pk_coll1)")
    (sld_image_r "cmim_subs1" "cadp6(pk_coll1)")
  )
  (if (= (substr cmbclst  81  1) "1")
    (sld_image_c "cmim_subs2" "cadp6(pk_coll2)")
    (sld_image_r "cmim_subs2" "cadp6(pk_coll2)")
  )

  (setq ttt2 (ai_strtrim (substr cmbclst  83  1)))
  (cond ((= ttt2 "1") (set_tile "cmr_shor1" "1"))
        ((= ttt2 "2") (set_tile "cmr_shor2" "1"))
        (T            (set_tile "cmr_shor0" "1"))
  )

  (setq ttt3 (ai_strtrim (substr cmbclst  84  1)))
  (cond ((= ttt2 "1") (set_tile "cmr_sver1" "1"))
        ((= ttt2 "2") (set_tile "cmr_sver2" "1"))
        (T            (set_tile "cmr_sver0" "1"))
  )

  (princ)
)

(defun cmb_inslst (/ cmb_lstc)
  (setq cmbIP T)
  (setq cmb_lstc nil
        pn       0)
  (if (/= cmb_lsc 0)
    (repeat cmb_lsc
      (setq cmb_lstc (append cmb_lstc (list (nth pn cmb_lst))))
      (setq pn (1+ pn))
    )
  )
  (setq cmb_lstc (append cmb_lstc cmb_lsto))
  (repeat (- (length cmb_lst) pn)
    (setq cmb_lstc (append cmb_lstc (list (nth pn cmb_lst))))
    (setq pn (1+ pn))
  )
  (setq cmb_lst cmb_lstc)
  (cmb_updbox "cml_list1" cmb_lst cmb_lsc)
  (princ)
)

(defun cmb_dellst (/ cmb_lstc)
  (setq cmbIP T)
  (setq cmb_lstc nil
        pn       0)
  (repeat (length cmb_lst)
    (if (/= pn cmb_lsc)
      (progn
        (setq cmb_lstc (append cmb_lstc (list (nth pn cmb_lst))))
      )
    )
    (setq pn (1+ pn))
  )
  (if (= (length cmb_lstc) 0)
    (setq cmb_lstc (append cmb_lstc cmb_lsto))
  )
  (if (= (- (length cmb_lst) 1) cmb_lsc)
    (setq cmb_lsc (- (length cmb_lstc) 1))
  )
  (setq cmb_lst cmb_lstc)
  (cmb_updbox "cml_list1" cmb_lst cmb_lsc)
  (set_tile "cml_list1" (itoa cmb_lsc))
  (set_tile "cml_list1" (itoa cmb_lsc))

  (princ)
)

(defun cmb_applst ()
  ; Append new list
  (setq cmbIP T)
  (setq cmb_lst (append cmb_lst cmb_lsto)
        cmb_lsc (- (length cmb_lst) 1)
  )
  ; update dialog box ....
  (cmb_updbox "cml_list1" cmb_lst cmb_lsc)
  ; reset dialog .........
  (cmb_lst_set (nth cmb_lsc cmb_lst))
  (princ)
)
(defun cmbf_autopage (cma_1)
  (setq cmb_autopage cma_1)
  (if (= cmb_autopage "0")
    (progn
      (mode_tile "cme_loc" 0)
      (setq cmb_alst (cdr cmb_olst))
    ) ; end progn
    (progn
      (mode_tile "cme_loc" 1)
      (setq cmb_alst cmb_olst)
    ); end progn
  ); end if.
  (princ)
)

(defun cmb_editn (cmas1_0 cmas1_1 cmas1_2 cmas1_3 cmas1_4 cmas1_5 cmas1_6)
  (if (= (substr (nth cmb_lsc cmb_lst) cmas1_1 cmas1_2) "N")
    (progn
      (sld_image_r cmas1_0 cmas1_6)
      (cmb_edit cmas1_0 cmas1_1 cmas1_2 cmas1_3 cmas1_4 " ")
    )
    (progn
      (sld_image_c cmas1_0 cmas1_6)
      (cmb_edit cmas1_0 cmas1_1 cmas1_2 cmas1_3 cmas1_4 "N")
  ) )
  (princ)
)
(defun cmb_edits (cmas1_0 cmas1_1 cmas1_2 cmas1_3 cmas1_4 cmas1_5 cmas1_6)
  (if (= (rem (atoi (substr (nth cmb_lsc cmb_lst) cmas1_1 cmas1_2)) 2) 1)
    (progn
      (sld_image_r cmas1_0 cmas1_6)
      (cmb_edit cmas1_0 cmas1_1 cmas1_2 cmas1_3 cmas1_4 " ")
    )
    (progn
      (sld_image_c cmas1_0 cmas1_6)
      (cmb_edit cmas1_0 cmas1_1 cmas1_2 cmas1_3 cmas1_4 "1")
  ) )
  (princ)
)

(defun cmb_edit (cma_0 cma_1 cma_2 cma_3 cma_4 cma_5
                 / cmb_lstc cmb_lstb cmb_lstb0 cmb_lstb1 cmb_lstb2 cmb_lstb3)
  (if (/= (ai_strtrim (substr (nth cmb_lsc cmb_lst) cma_1 cma_2))
          (ai_strtrim cma_5))
    (progn
      (setq cmbIP T)
      (setq cmb_lstc nil
            pn       0)
      (if (/= cmb_lsc 0)
        (repeat cmb_lsc
          (setq cmb_lstc (append cmb_lstc (list (nth pn cmb_lst))))
          (setq pn (1+ pn))
        )
      )
      (setq cmb_lstb0 (nth pn cmb_lst))
      (setq cmb_lstb1 (substr cmb_lstb0 1 (- cma_1 1)))
      (setq cmb_lstb2 cma_5)

      (repeat (- cma_2 (strlen cma_5))
        (if (= cma_3 0)
          (setq cmb_lstb2 (strcat cmb_lstb2 " "))
          (setq cmb_lstb2 (strcat " " cmb_lstb2))
      ) )
      (setq cmb_lstb3 (substr cmb_lstb0 (+ cma_1 cma_2)))
      (setq cmb_lstb  (strcat cmb_lstb1 cmb_lstb2 cmb_lstb3))
      (setq cmb_lstc  (append cmb_lstc (list cmb_lstb)))
      (setq pn (1+ pn))
      (repeat (- (length cmb_lst) pn)
        (setq cmb_lstc (append cmb_lstc (list (nth pn cmb_lst))))
        (setq pn (1+ pn))
      )
      (setq cmb_lst cmb_lstc)
      (cmb_updbox "cml_list1" cmb_lst cmb_lsc)
  ) )
  (if (= cma_4 1) (progn (cmb_actnext cma_0)))
  (princ)
)

(defun C:Column_List_Draw ()
;  (setq cmb_lst '())
  (if (not ai_strtrim) (load "ai_utils"))
  (cadpl)
  (princ "\n>> COLUMN List Auto Drawing") 
  (lisp_init)
;  (setq cmbIP nil) (setq cmbFn nil)
  (setq cmb_lsto (list "  ,                ,3,    ,    ,    ,        ,    ,    ,    ,    ,    ,  ,  , ,  ,  "))
  (setq cmb_olst (list "cme_loc" "cme_cname"
                       "cme_wid"  "cme_dep"  "cme_main"
                       "cme_cst1" "cme_cst2" "cme_cst3" "cme_cst4"
                       "cme_hoop" "cme_hoph" "cme_hopv"
                       "cme_hwid" "cme_hwb"  "cme_hdep" "cme_hpl"
  )              ); end setq.
  (if cmb_autopage
    (setq cmb_alst (cdr cmb_olst))
    (setq cmb_alst cmb_olst)); end if.

  (setvar "cmdecho" 0)                  ; load dialog
  (setq dcl_id (load_dialog "col.dcl")) ; new  dialog
  (setq cmvrun_if T)
  (while cmvrun_if
    (if (not (new_dialog "clmn" dcl_id)) (exit))
    ;(setq cmbFn cmbFns cmbIP nil);(cmb_mode_Enable);(cmb_lst_ncre);list creat
    (setvar "blipmode" 0)
    (cmsf_start)
              ;(setq cmbFn (strcat cadp_path "\\column.dat") cmbIP nil cmb_lsc 0)
              (setq cmbFn (strcat cadp_path "\\lisp\\column.dat") cmbIP nil cmb_lsc 0) ; modified by lado
              ; File open ->
              ; read list, first record set.......
              (cmb_Flc)
              ; list box setting.. function call..
              (cmb_updbox "cml_list1" cmb_lst cmb_lsc)
              ; list box current setting..........
              (set_tile "cml_list1" "0")
              ; dialog box enable ................
              ;(cmb_mode_enable)
              (cmb_lst_set (nth 0 cmb_lst))
			  (set_tile "cme_file_name" cmbFn)
    (if (= cmvRun_if 3)
      (progn
         ; list box setting.. function call......
         (cmb_updbox "cml_list1" cmb_lst cmb_lsc)
         ; list box current setting..............
         (set_tile "cml_list1" "0")
         ; dialog box enable ....................
         ;(cmb_mode_enable)
         (cmb_lst_set (nth 0 cmb_lst))
    ) )
    (setq cmvRun_if (start_dialog))
    (cond ((= cmvRun_if 3)
           ;;;;;;;;;;;;;;;(test)
           (cmdf_fix)
          )
          (t
            (setq cmvrun_if nil)
          )
    )
  )
  (unload_dialog dcl_id)
  (lisp_reco)
  (princ)
)

(defun cmb_actnext (cma_1 / cmt_1)
  (setq cmt_1 (member cma_1 cmb_alst))
  (cond ((= cmt_1 nil) (princ))
        ((= (length cmt_1) 1)
         (mode_tile (car  cmb_alst) 2)
        )
        (t
         (mode_tile (cadr cmt_1) 2)
        )
  )
  (princ)
)

(defun cmdf_fixmaxc (/ max_x max_y wfn rd_rec cm_wid cm_dep)
  (setq wfn 0)
  (while (setq rd_rec (nth wfn cmb_lst))
    ; X, Y ˆt·i Ã¡ÑÅ.
    (setq max_x  (atoi (substr rd_rec  1 1))   ;;;//;; Locate X.
          max_y  (atoi (substr rd_rec  2 1))   ;;;//;; Locate Y.
          cm_wid (atoi (substr rd_rec 23 4))   ;;;//;; girder width
          cm_dep (atoi (substr rd_rec 28 4)))  ;;;//;; girder depth
    ; Xµi Ça‹¡Ÿi §¡Ša Ðe”a.
    (if (<= cm_max_x max_x) (setq cm_max_x max_x))
    ; Yµi Ça‹¡Ÿi §¡Ša Ðe”a.
    (if (<= cm_max_y max_y) (setq cm_max_y max_y))
    ; Width Ça‹¡Ÿi §¡Ša Ðe”a.
    (if (<= cm_widmax cm_wid) (setq cm_widmax cm_wid))
    ; Depth Ça‹¡Ÿi §¡Ša Ðe”a.
    (if (<= cm_depmax cm_dep) (setq cm_depmax cm_dep))(princ ".")
    ; LOOP»wˆaÃ¡ µe¬e.
    (setq wfn (+ wfn 1))
  )
  (princ)
)

(defun cmdf_fix ()
  ; Size Checking... Draw max checking.
  (setq cm_max_x  0 cm_max_y 0 cm_widmax 0 cm_depmax 0); end setq
  (cmdf_fixmaxc) ;  ¥¡· ÂA” Ça‹¡Ÿi µe¬eÐe”a.
                 ;  cmb_lst List¥e®º— ¥¡·Ça‹¡· ÂA”ˆt ¬é¸÷.

  ;  ¥¡ Ÿ¡¯aËa ‹aŸ¡“e ‹¡“w ‹¡¥¥ POINT.
  (setq cm_basept (getpoint "\n±âÁØÁ¡: "))
  (if (= cm_basept nil) (setq cm_basept (list 0 0 0))) ; ·³bˆt ˆñ¸÷£¹ ®¸÷.

  ;; Screen size max checking.
  (setq cusc_view (getvar "viewsize"))       ; Ñe¹A ÑÁ¡e· ®»¢Ça‹¡ ¬é¸÷.
  (setq cusc      (getvar "dimscale"))       ; Ñe¹A ®Ã¡ SCALE ¬é¸÷.
  (setq cmb_txsc  (* (getvar "ltscale") 3))  ; Ñe¹A· ¢…¸a Ça‹¡¥e® ÑÉ”w.

  ;; ˆbˆb ‹¡¥¥ Ça‹¡¬é¸÷Ðe”a.
  (setq cm_sz0 (* cusc          30)     ; Title TEXT AREA Ça‹¡¬é¸÷.
        cm_sz1 (* cusc          8)      ; TEXT AREA Ça‹¡¬é¸÷.
        cm_sz2 (+ (* cm_depmax  1.195)  ; ¥¡ ÑwÈ· ®Íw Ça‹¡.
                  (* cm_sz1 3.5))       ; ........................
        cm_sz3 (* cusc          9)      ; ¥¡· ·¡Ÿq·¡ ³aµa»© ‰·ˆe.
        cm_sz4 (* cusc          31)     ; ´·¯¢· Ça‹¡
        cm_sz5 (+ (* cm_widmax  1.195)  ; ¥¡ ÑwÈ· ®Íw Ça‹¡.E
                  (* cm_sz1 5))
  )
  ;;//;; Zoom point Cal

  (setq cm_szx    cm_sz5
        cm_szy    (+ (* cm_sz1 3) cm_sz2 cm_sz3)
        cm_minpt  (list (+ (+ cm_sz4 (/ cm_sz4 2)) (car cm_basept)) (cadr cm_basept)))
  (setq cm_pt_x (car  cm_minpt)
        cm_pt_y (cadr cm_minpt))

  (setvar "osmode" 0)
  (command "zoom" "w" cm_basept
                      (setq aaa (list  (+ (car cm_minpt) (* cm_szx  cm_max_y))
                                       (+ (cadr cm_minpt) (* cm_szy  cm_max_x))
                      )))
 ; ‹¡¥¥¬é¡w¦¦… ÀáŸ¡ ¦¦….
  (setq cm_minpt1 cm_minpt
        cm_minpt2 (polar cm_minpt1 0         (* cm_szx  cm_max_y))
        cm_minpt3 (polar cm_minpt2 (dtr 90)  (* cm_szy  cm_max_x))
        cm_minpt4 (polar cm_minpt1 (dtr 90)  (* cm_szy  cm_max_x))
        cm_minpt5 (polar cm_minpt1 (dtr 180) (+ cm_sz4 (/ cm_sz4 2)))
        cm_minpt6 (polar cm_minpt4 (dtr 180) (+ cm_sz4 (/ cm_sz4 2)))
  )
  (setlayer "C29")
  (command "line" cm_minpt1 cm_minpt2 cm_minpt3 cm_minpt4
                  cm_minpt1 cm_minpt5 cm_minpt6 cm_minpt4 "")

 ; ·±¯¡ ¥e® ÑÉ”w. column ´·¯¢ ‹aŸ¡‹¡¥e®.
  (setq cm_minptt1 (polar cm_minpt1 0       cm_szx))
  (setq cm_minptt2 (polar cm_minpt4 (dtr 0) cm_szx))
  (repeat (- cm_max_y 1)
    (command "line" cm_minptt1 cm_minptt2 "")
   (setq cm_minptt1 (polar cm_minptt1 0 cm_szx))
    (setq cm_minptt2 (polar cm_minptt2 0 cm_szx))
  )
  (setq cm_minptt1 cm_minpt5)
  (setq cm_minptt2 cm_minpt2)
  (setlayer "C22")
  (command "text" "m" (cmbf_textmid cm_minptt1 cm_sz1 0 (+ cm_sz4 (/ cm_sz4 2)) (dtr 90))
                   cmb_txsc "0" "Additional hoop")
  (setq cm_minptt0 (polar cm_minptt1 (dtr 90)  cm_sz1))
  (setlayer "C29")
  (command "line" cm_minptt0 (polar cm_minptt2 (dtr 90)  cm_sz1) "")
  (setlayer "C22")
  (command "text" "m" (cmbf_textmid cm_minptt0 cm_sz1 0 (+ cm_sz4 (/ cm_sz4 2)) (dtr 90))
                   cmb_txsc "0" "Hoop-bar")
  (setq cm_minptt0 (polar cm_minptt1 (dtr 90)  (* cm_sz1 2)))
  (setlayer "C29")
  (command "line" cm_minptt0 (polar cm_minptt2 (dtr 90)  (* cm_sz1 2)) "")
  (setlayer "C22")
  (command "text" "m" (cmbf_textmid cm_minptt0 cm_sz1 0 (+ cm_sz4 (/ cm_sz4 2)) (dtr 90))
                   cmb_txsc "0" "Main-bar")
  (setq cm_minptt0 (polar cm_minptt1 (dtr 90)  (* cm_sz1 3)))
  (setlayer "C29")
  (command "line" cm_minptt0 (polar cm_minptt2 (dtr 90)  (* cm_sz1 3)) "")
  (setlayer "C22")
  (command "text" "m" (cmbf_textmid cm_minptt0 cm_sz2 0 (+ cm_sz4 (/ cm_sz4 2)) (dtr 90))
                   cmb_txsc "0" "Shape")
  (setq cm_minptt0 (polar cm_minptt1 (dtr 90)  (+ (* cm_sz1 3) cm_sz2)))
  (setlayer "C29")
  (command "line" cm_minptt0 (polar cm_minptt2 (dtr 90)  (+ (* cm_sz1 3) cm_sz2)) "")
  (setlayer "C22")
  (command "text" "m" (cmbf_textmid cm_minptt0 cm_sz3 0 (+ cm_sz4 (/ cm_sz4 2)) (dtr 90))
                   cmb_txsc "0" "Symbol")

  (setq cm_minptt1 (polar cm_minpt5 (dtr 90) cm_szy))
  (setq cm_minptt2 (polar cm_minpt2 (dtr 90) cm_szy))
  (repeat (- cm_max_x 1)
    (setlayer "C29")
    (command "line" cm_minptt1 cm_minptt2 "")
    (setlayer "C22")
    (command "text" "m" (cmbf_textmid cm_minptt1 cm_sz1 0 (+ cm_sz4 (/ cm_sz4 2)) (dtr 90))
                     cmb_txsc "0" "Additional hoop")
    (setq cm_minptt0 (polar cm_minptt1 (dtr 90)  cm_sz1))
    (setlayer "C29")
    (command "line" cm_minptt0 (polar cm_minptt2 (dtr 90) cm_sz1) "")
    (setlayer "C22")
    (command "text" "m" (cmbf_textmid cm_minptt0 cm_sz1 0 (+ cm_sz4 (/ cm_sz4 2)) (dtr 90))
                     cmb_txsc "0" "Hoop-bar")
    (setq cm_minptt0 (polar cm_minptt1 (dtr 90)  (* cm_sz1 2)))
    (setlayer "C29")
    (command "line" cm_minptt0 (polar cm_minptt2 (dtr 90)  (* cm_sz1 2)) "")
    (setlayer "C22")
    (command "text" "m" (cmbf_textmid cm_minptt0 cm_sz1 0 (+ cm_sz4 (/ cm_sz4 2)) (dtr 90))
                     cmb_txsc "0" "Main-bar")
    (setq cm_minptt0 (polar cm_minptt1 (dtr 90)  (* cm_sz1 3)))
    (setlayer "C29")
    (command "line" cm_minptt0 (polar cm_minptt2 (dtr 90)  (* cm_sz1 3)) "")
    (setlayer "C22")
    (command "text" "m" (cmbf_textmid cm_minptt0 cm_sz2 0 (+ cm_sz4 (/ cm_sz4 2)) (dtr 90))
                     cmb_txsc "0" "Shape")
    (setq cm_minptt0 (polar cm_minptt1 (dtr 90)  (+ (* cm_sz1 3) cm_sz2)))
    (setlayer "C29")
    (command "line" cm_minptt0 (polar cm_minptt2 (dtr 90)  (+ (* cm_sz1 3) cm_sz2)) "")
    (setlayer "C22")
    (command "text" "m" (cmbf_textmid cm_minptt0 cm_sz3 0 (+ cm_sz4 (/ cm_sz4 2)) (dtr 90))
                     cmb_txsc "0" "Symbol")
    (setq cm_minptt1 (polar cm_minptt1 (dtr 90) cm_szy))
    (setq cm_minptt2 (polar cm_minptt2 (dtr 90) cm_szy))
  )
  (cmdf_draw) ; column list draw........

  (princ)
)

(defun cmdf_draw ()
  (setq cm_maxpt (polar cm_minpt (dtr 90) (* cm_szy cm_max_x)))
  (setq wfn 0)
  (while (setq rd_rec (nth wfn cmb_lst))
    (cmdf_read rd_rec) ;;....X, Y ˆt·i Ã¡ÑÅ....;; ; column LIST ‹¡º… ¶áÃ¡ ‰¬e.
    (setq cm_minpt1
          (list (+ (car  cm_maxpt)
                   (* cm_szx (- cm_lcy 1))
                )
                (- (cadr cm_maxpt)
                   (* cm_szy (- cm_lcx 1))
    )     )     )
    ;;(princ "\n cm_lcx=")(princ cm_lcx)
    ;;(princ "\n cm_lcy=")(princ cm_lcy)
    ;;(getpoint cm_minpt1)
    ;;‹aŸ¡“e Ñw¯¢·i ‰i¸÷Ðaµa ¦…‹¡ Ðe”a.
    (setlayer "C22")
    (command "text" "m" (cmbf_textmid cm_minpt1 cm_sz3 0 cm_sz5 (dtr 270))
                        cmb_txsc "0" (ai_strtrim cm_name))
    ;(stop);(/ bm_sz2  3.4)
    (setq cmdp_0 (list (+ (car  cm_minpt1) (/ cm_sz5 2.0))
                       (- (cadr cm_minpt1) (/ cm_sz2 3.4) cm_sz3)))
    ;(getpoint cmdp_0)
    (cmdf_drs_d1 cmdp_0 cm_cst1 cm_cst2 cm_cst3 cm_cst4 nil (* cusc 1.75))

    (setq cmdp_1 (list (+ (car  cm_minpt1) (/ cm_sz5 2.0))
                       (- (cadr cm_minpt1) (- cm_sz3 cm_sz1) cm_sz2 (/ cm_sz1 2.0))))
    (setlayer "C22")
    (command "text" "m" cmdp_1 (* cusc 3) "0" "ALL")

    (setq cmdp_1 (list (+ (car  cm_minpt1) (/ cm_sz5 2.0))
                       (- (cadr cm_minpt1) cm_sz3 cm_sz2 (/ cm_sz1 2.0))))
    (setlayer "C22")
    (command "text" "m" cmdp_1 (* cusc 3) "0"
                        (strcat (rtos (+ cm_cst1 cm_cst2 cm_cst3 cm_cst4) 2 0)
                        "-" cm_mainty))

    (setq cmdp_1 (list (+ (car  cm_minpt1) (/ cm_sz5 2.0))
                       (- (cadr cm_minpt1) cm_sz3 cm_sz2 cm_sz1 (/ cm_sz1 2.0))))
    (setlayer "C22")
    (command "text" "m" cmdp_1 (* cusc 3) "0"
                        (strcat cm_hoop "-@" (rtos cm_hoph 2 0)))
    (setq cmdp_1 (list (+ (car  cm_minpt1) (/ cm_sz5 2.0))
                       (- (cadr cm_minpt1) cm_sz3 cm_sz2 cm_sz1 cm_sz1 (/ cm_sz1 2.0))))
    (setlayer "C22")
    (command "text" "m" cmdp_1 (* cusc 3) "0" (strcat cm_hoop "-@" (rtos cm_hopv 2 0)))
    (if (and (/= cm_hbx 0) (/= cm_hby 0) (/= cm_hly 0) (/= cm_hlx 0))
      (progn
        (setq cmdp_1 (list (+ (car  cm_minpt1) (/ cm_sz5 2.0))
                           (- (cadr cm_minpt1) (- cm_sz3 cm_sz1 cm_sz1) cm_sz2 (/ cm_sz1 2.0))))
        (setlayer "C22")
        (command "text" "m" cmdp_1 (* cusc 3) "0"
                 (strcat (rtos cm_hbx 2 0) "x"
                         (rtos cm_hby 2 0) "x"
                         (rtos cm_hly 2 0) "x"
                         (rtos cm_hlx 2 0)
                 )
        )
      )
    );(gc);(mem)
    (setq wfn (+ wfn 1))
  )
  ; cm_maxpt  ; cm_minpt  ; cm_szx  ; cm_szy  ;(repeat cm_max_y)
  ;;//;; "¦    Ñ¡"  ;//; "Ñw    È"  ;//; "º    ‹e"  ;//; "”    ‹e"  ;//; "¥¡¹¡”‹e"
  (princ)
)

(defun cmbf_textmid (cma_1   ;cm_minptt1
                     cma_2   ;cm_sz1
                     cma_3   ;0
                     cma_4   ;cm_sz4
                     cma_5   ;(dtr 90)
                    )
  (polar (polar cma_1 cma_5 (/ cma_2 2.0))
         cma_3 (/ cma_4 2.0)
) )

(defun cmdf_read (cma_1)
  (setq cm_lcx   (atoi (substr cma_1   1 1)))  ;//;; Locate x.
  (setq cm_lcy   (atoi (substr cma_1   2 1)))  ;//;; Locate y.
  (setq cm_name        (substr cma_1   4 16))  ;//;; Girder name
  (setq cm_qua         (substr cma_1  21 1))   ;//;; Girder quantity
  (setq cm_wid   (atoi (substr cma_1  23 4)))  ;//;; Girder width
  (setq cm_dep   (atoi (substr cma_1  28 4)))  ;//;; Girder depth
  (setq cm_mainty      (substr cma_1  33 4))   ;//;; Main bar type
  (setq cm_cst1  (atoi (substr cma_1  38 2)))  ;//;; Steel Up
  (setq cm_cst2  (atoi (substr cma_1  40 2)))  ;//;; Steel Left
  (setq cm_cst2  (- cm_cst2 2)) (if (< cm_cst2 0) (setq cm_cst2 0))
  (setq cm_cst3  (atoi (substr cma_1  42 2)))  ;//;; Steel Right
  (setq cm_cst3  (- cm_cst3 2)) (if (< cm_cst3 0) (setq cm_cst3 0))
  (setq cm_cst4  (atoi (substr cma_1  44 2)))  ;//;; Steel Down
  (setq cm_hoop        (substr cma_1  47 4))   ;//;; Hoop steel type
  (setq cm_hoph  (atoi (substr cma_1  52 4)))  ;//;; Hoop steel horizontal
  (setq cm_hopv  (atoi (substr cma_1  57 4)))  ;//;; Hoop steel vertical
  (setq cm_hbx   (atoi (substr cma_1  62 4)))  ;//;; Hsteel width
  (setq cm_hby   (atoi (substr cma_1  67 4)))  ;//;; Hsteel depth
  (setq cm_hly   (atoi (substr cma_1  72 2)))  ;//;; Hsteel wb
  (setq cm_hlx   (atoi (substr cma_1  75 2)))  ;//;; Hsteel pl

  (setq cm_sub0        (substr cma_1  78 1))   ;//;; Supplement bar type
  (setq cm_sub1  (atoi (substr cma_1  80 1)))  ;//;; Supplement bar type
  (setq cm_sub2  (atoi (substr cma_1  81 1)))  ;//;; Supplement bar type
  (setq cm_subh  (atoi (substr cma_1  83 1)))  ;//;; Supplement bar type
  (setq cm_subv  (atoi (substr cma_1  84 1)))  ;//;; Supplement bar type
  (princ)
)

(defun cmdf_drs_d1 (cmav_p1 cmav_v1 cmav_v2 cmav_v3 cmav_v4 cmav_t4 cmav_v5)
  (if (= cm_qua "R")
    (progn
      ;                            cmav_p1
      ;  cmdpf_1  +----------------+----------------+ cmdpf_2
      ;  cmdpf_5  | +-----------------------------+ | cmdpf_6
      ;           | |                             | |
      ;           | |   *                     *   | |
      ;           | | cmdpf_9            cmdpf_10 | |
      ;           | |                             | |
      ;           | |                             | |
      ;           | |              + cmdpf_13     | |
      ;           | |                             | |
      ;           | |                             | |
      ;           | | cmdpf_12           cmdpf_11 | |
      ;           | |   *                     *   | |
      ;           | |                             | |
      ;  cmdpf_8  | +-----------------------------+ | cmdpf_7
      ;  cmdpf_4  +---------------------------------+ cmdpf_3
      ;  cm_qua   cm_wid   cm_dep
          (setq cmdpf_1  (list (- (car  cmav_p1) (/ cm_wid 2.0)) (cadr cmav_p1))
                cmdpf_2  (list (+ (car  cmdpf_1) cm_wid)         (cadr cmdpf_1))
                cmdpf_3  (list    (car  cmdpf_2)                 (- (cadr cmdpf_2) cm_dep))
                cmdpf_4  (list (- (car  cmdpf_3) cm_wid)         (cadr cmdpf_3))

                cmdpf_5  (list (+ (car  cmdpf_1) 25)             (- (cadr cmdpf_1) 25))
                cmdpf_6  (list (- (car  cmdpf_2) 25)             (- (cadr cmdpf_2) 25))
                cmdpf_7  (list (- (car  cmdpf_3) 25)             (+ (cadr cmdpf_3) 25))
                cmdpf_8  (list (+ (car  cmdpf_4) 25)             (+ (cadr cmdpf_4) 25))
          )
      ;) )
      ; finish line layer group
      (setlayer "C12") ;(command "layer" "s" "fin" "")
      (command "line" cmdpf_1 cmdpf_2 cmdpf_3 cmdpf_4 "c")
      ;(getpoint "\n cmdpf_1" cmdpf_1)(getpoint "\n cmdpf_2" cmdpf_2)(getpoint "\n cmdpf_3" cmdpf_3)(getpoint "\n cmdpf_4" cmdpf_4)
      ;    col line layer group
      (setlayer "C02")  ;(command "layer" "s" "col" "")
      (command "line" cmdpf_5 cmdpf_6 cmdpf_7 cmdpf_8 "c")
      (setq dis (/ (- cm_wid 100) (- cm_cst1 1)))

      (setq cmdpf_9  (polar cmdpf_1  (dtr   0) 50))
      (setq cmdpf_9  (polar cmdpf_9  (dtr 270) 50))
      (setq cmdpf_10 (polar cmdpf_2  (dtr 180) 50))
      (setq cmdpf_10 (polar cmdpf_10 (dtr 270) 50))
      (setq cmdpf_11 (polar cmdpf_3  (dtr 180) 50))
      (setq cmdpf_11 (polar cmdpf_11 (dtr  90) 50))
      (setq cmdpf_12 (polar cmdpf_4  (dtr   0) 50))
      (setq cmdpf_12 (polar cmdpf_12 (dtr  90) 50))
      ;(getpoint "\n cmdpf_9 "  cmdpf_9) (getpoint "\n cmdpf_10 " cmdpf_10)
      ;(getpoint "\n cmdpf_11 " cmdpf_11)(getpoint "\n cmdpf_12 " cmdpf_12)
      (if (> cm_cst1 1) ;
        (progn
          (setq cm_dis1 (/ (- cm_wid 100) (- cm_cst1 1)))

          (command "circle" cmdpf_9 "13")
          (setq cm_ecn1 (entlast))
          (command "array" "l" "" "r" "1" cm_cst4 cm_dis1)
          (setq cm_ecn3 (entlast))
      ) )

      (if (> cm_cst2 0) ;
        (progn
          (setq cm_dis2 (/ (- cm_dep 100) (+ cm_cst2 1)))
          (if (= cm_cst1 0)
            (progn
              (command "circle" cmdpf_9 "13")
              (setq cm_ecn1 (entlast))
          ) )
          (command "array" cm_ecn1 "" "r" (+ cm_cst2 1) "1" (- cm_dis2))
          (setq cm_ecn2 (entlast))
      ) )

      (if (> cm_cst3 0) ;
        (progn
          (setq cm_dis3 (/ (- cm_dep 100) (+ cm_cst3 1)))
          (if (= cm_cst1 0)
            (progn
              (command "circle" cmdpf_10 "13")
              (setq cm_ecn3 (entlast))
          ) )
          (command "array" cm_ecn3 "" "r" (+ cm_cst3 1) "1" (- cm_dis3))
      ) )
      (if (> cm_cst4 1) ;
        (progn
          (setq cm_dis4 (/ (- cm_wid 100) (- cm_cst4 1)))
          (command "circle" cmdpf_12 "13")
          (setq cm_ecn2 (entlast))
          (command "array" cm_ecn2 "" "r" "1" cm_cst4 cm_dis4)
      ) )

      (setq cmdpfu_1 nil cmdpfu_2 nil cmdpfl_1 nil cmdpfl_2 nil
            cmdpfr_1 nil cmdpfr_2 nil cmdpfd_1 nil cmdpfd_2 nil)
      (if (/= cm_sub0 "N")
        (progn
          (setq cmdpfmu_1 nil cmdpfmu_2 nil
                cmdpfml_1 nil cmdpfml_2 nil
                cmdpfmr_1 nil cmdpfmr_2 nil
                cmdpfmd_1 nil cmdpfmd_2 nil)
          (if (or
                  (and (= cm_sub1 1)
                       (> cm_cst1 2) (> cm_cst2 0)
                       (> cm_cst3 0) (> cm_cst4 2)
                  )
                  (and (= cm_subv 1)
                       (> cm_cst1 2) (> cm_cst2 0)
                       (> cm_cst3 0) (> cm_cst4 2)
                  )
              )
            (progn
              (if (= (rem cm_cst1 2) 1)
                (progn
                  (setq cmdpfmu_1 (list (+ (car cmdpf_9)
                                          (* cm_dis1
                                             (fix (/ cm_cst1 2.0))
                                          )
                                          -13)
                                       (cadr cmdpf_9)
                                 )
                        cmdpfmu_2 (list (+ (car cmdpf_9)
                                          (* cm_dis1
                                             (fix (/ cm_cst1 2.0))
                                          )
                                          13)
                                       (cadr cmdpf_9)
                                 )
                  )
                )
                (progn
                  (setq cmdpfmu_1 (list (+ (car cmdpf_9)
                                          (* cm_dis1
                                             (- (fix (/ cm_cst1 2.0)) 1)
                                          )
                                          -13)
                                       (cadr cmdpf_9)
                                 )
                        cmdpfmu_2 (list (+ (car cmdpf_9)
                                          (* cm_dis1
                                             (fix (/ cm_cst1 2.0))
                                          )
                                          13)
                                       (cadr cmdpf_9)
                                 )
                  )
                )
              )
              ;(getpoint "\n cmdpf_9" cmdpf_9)
              ;(getpoint "\n cmdpfmu_1" cmdpfmu_1)
              ;(getpoint "\n cmdpfmu_2" cmdpfmu_2)
          ) )

          (if (or
                  (and (= cm_sub1 1)
                       (> cm_cst1 2) (> cm_cst2 0)
                       (> cm_cst3 0) (> cm_cst4 2)
                  )
                  (and (= cm_subh 1)
                       (> cm_cst1 2) (> cm_cst2 0)
                       (> cm_cst3 0) (> cm_cst4 2)
                  )
              )
            (progn
              (if (= (rem cm_cst3 2) 1)
                (progn
                  ;(princ "\n check 1")(princ "\n check 1")
                  ;(princ "\n check 1")(princ "\n check 1")
                  (setq cmdpfmr_1 (list (car cmdpf_10)
                                       (- (cadr cmdpf_10)
                                          (* cm_dis3 (+ (fix (/ cm_cst3 2.0)) 1))
                                          -13)
                                 )
                        cmdpfmr_2 (list (car cmdpf_10)
                                       (- (cadr cmdpf_10)
                                          (* cm_dis3
                                             (+ (fix (/ cm_cst3 2.0))
                                                1
                                          )  )
                                          13)
                                 )
                  )
                )
                (progn
                  ;(princ "\n check 2")(princ "\n check 2")
                  ;(princ "\n check 2")(princ "\n check 2")
                  (setq cmdpfmr_1 (list (car cmdpf_10)
                                       (- (cadr cmdpf_10)
                                          (* cm_dis3
                                             (fix (/ cm_cst3 2.0))
                                          )
                                          -13)
                                 )
                        cmdpfmr_2 (list (car cmdpf_10)
                                       (- (cadr cmdpf_10)
                                          (* cm_dis3
                                             (+ (fix (/ cm_cst3 2.0)) 1)
                                          )
                                          13)
                                 )
              ) ) )
              ;(getpoint "\n cmdpf_9" cmdpf_9)
              ;(getpoint "\n cmdpfmr_1" cmdpfmr_1)
              ;(getpoint "\n cmdpfmr_2" cmdpfmr_2)
              ;(stop)
          ) )
          ;;(getpoint "\n cmdpfu_1" cmdpfu_1)
          ;;(getpoint "\n cmdpfu_2" cmdpfu_2)
          (if (or
                  (and (= cm_sub1 1)
                       (> cm_cst1 2) (> cm_cst2 0)
                       (> cm_cst3 0) (> cm_cst4 2)
                  )
                  (and (= cm_subv 1)
                       (> cm_cst1 2) (> cm_cst2 0)
                       (> cm_cst3 0) (> cm_cst4 2)
                  )
              )
            (progn
              (if (= (rem cm_cst2 2) 1)
                (progn
                  ;(princ "\n check 1")(princ "\n check 1")
                  ;(princ "\n check 1")(princ "\n check 1")
                  (setq cmdpfml_1 (list (car cmdpf_9)
                                       (- (cadr cmdpf_9)
                                          (* cm_dis2
                                             (+ (fix (/ cm_cst2 2.0)) 1)
                                          )
                                          -13)
                                 )
                        cmdpfml_2 (list (car cmdpf_9)
                                       (- (cadr cmdpf_9)
                                          (* cm_dis2
                                             (+ (fix (/ cm_cst2 2.0))
                                                1
                                          )  )
                                          13)
                                 )
                  )
                )
                (progn
                  ;(princ "\n check 2")(princ "\n check 2")
                  ;(princ "\n check 2")(princ "\n check 2")
                  (setq cmdpfml_1 (list (car cmdpf_9)
                                       (- (cadr cmdpf_9)
                                          (* cm_dis2
                                             (fix (/ cm_cst2 2.0))
                                          )
                                          -13)
                                 )
                        cmdpfml_2 (list (car cmdpf_9)
                                       (- (cadr cmdpf_9)
                                          (* cm_dis2
                                             (+ (fix (/ cm_cst2 2.0)) 1)
                                          )
                                          13)
                                 )
              ) ) )
              ;(getpoint "\n cmdpf_9" cmdpf_9)
              ;(getpoint "\n cmdpfml_1" cmdpfml_1)
              ;(getpoint "\n cmdpfml_2" cmdpfml_2)
              ;(stop)
          ) )

          (if (or
                  (and (= cm_sub1 1)
                       (> cm_cst1 2) (> cm_cst2 0)
                       (> cm_cst3 0) (> cm_cst4 2)
                  )
                  (and (= cm_subv 1)
                       (> cm_cst1 2) (> cm_cst2 0)
                       (> cm_cst3 0) (> cm_cst4 2)
                  )
              )
            (progn
              (if (= (rem cm_cst4 2) 1)
                (progn
                  ;(princ "\n check 1")(princ "\n check 1")
                  ;(princ "\n check 1")(princ "\n check 1")
                  (setq cmdpfmd_1 (list (+ (car cmdpf_12)
                                          (* cm_dis4
                                             (fix (/ cm_cst4 2.0))
                                          )
                                          -13)
                                       (cadr cmdpf_12)
                                 )
                        cmdpfmd_2 (list (+ (car cmdpf_12)
                                          (* cm_dis4
                                             (fix (/ cm_cst4 2.0))
                                          )
                                          13)
                                       (cadr cmdpf_12)
                                 )
                  )
                )
                (progn
                  ;(princ "\n check 2");(princ "\n check 2")
                  ;(princ "\n check 2");(princ "\n check 2")
                  (setq cmdpfmd_1 (list (+ (car cmdpf_12)
                                          (* cm_dis4
                                             (- (fix (/ cm_cst4 2.0)) 1)
                                          )
                                          -13)
                                       (cadr cmdpf_12)
                                 )
                        cmdpfmd_2 (list (+ (car cmdpf_12)
                                          (* cm_dis4
                                             (fix (/ cm_cst4 2.0))
                                          )
                                          13)
                                       (cadr cmdpf_12)
                                 )
                  )
                )
              )
              ;;(getpoint "\n cmdpf_9" cmdpf_9)
              ;(getpoint "\n cmdpfmd_1" cmdpfmd_1)
              ;(getpoint "\n cmdpfmd_2" cmdpfmd_2)
          ) )

          ; cmdpfd_1
          (setq cmd_stap (getvar "aperture"))
          (setvar "aperture" 1)
          (if (= cm_sub1 1)
            (progn
              (if (and cmdpfmu_1 cmdpfml_1) (command "line" "tan" cmdpfmu_1 "tan" cmdpfml_1 ""))
              (if (and cmdpfml_2 cmdpfmd_1) (command "line" "tan" cmdpfml_2 "tan" cmdpfmd_1 ""))
              (if (and cmdpfmu_2 cmdpfmr_1) (command "line" "tan" cmdpfmu_2 "tan" cmdpfmr_1 ""))
              (if (and cmdpfmr_2 cmdpfmd_2) (command "line" "tan" cmdpfmr_2 "tan" cmdpfmd_2 ""))
          ) )
          (cond ((= cm_subh 1)
                 (if (and cmdpfml_1 cmdpfmr_1) (command "line" "tan" cmdpfml_1 "tan" cmdpfmr_1 ""))
                )
                ((and (= cm_subh 2)
                      (> cm_cst1 2) (> cm_cst2 0)
                      (> cm_cst3 0) (> cm_cst4 2))
                 (setq cmdpfml_1 (list (car cmdpf_9)
                                       (- (cadr cmdpf_9)
                                          (* cm_dis2
                                             (cond ((= cm_cst1  3)  1)
                                                   ((= cm_cst1  4)  1)
                                                   ((= cm_cst1  5)  1)
                                                   ((= cm_cst1  6)  2)
                                                   ((= cm_cst1  7)  2)
                                                   ((= cm_cst1  8)  2)
                                                   ((= cm_cst1  9)  3)
                                                   ((= cm_cst1 10)  3)
                                                   ((= cm_cst1 11)  3)
                                                   ((> cm_cst1 11)  4)
                                          )  )
                                          -13)
                                 )
                       cmdpfmr_1 (list (car cmdpf_10)
                                       (- (cadr cmdpf_10)
                                          (* cm_dis2
                                             (cond ((= cm_cst1  3)  1)
                                                   ((= cm_cst1  4)  1)
                                                   ((= cm_cst1  5)  1)
                                                   ((= cm_cst1  6)  2)
                                                   ((= cm_cst1  7)  2)
                                                   ((= cm_cst1  8)  2)
                                                   ((= cm_cst1  9)  3)
                                                   ((= cm_cst1 10)  3)
                                                   ((= cm_cst1 11)  3)
                                                   ((> cm_cst1 11)  4)
                                          )  )
                                          -13)
                                 )

                       cmdpfml_2 (list (car cmdpf_9)
                                       (- (cadr cmdpf_10)
                                          (* cm_dis2
                                             (cond ((= cm_cst1  3)  1)
                                                   ((= cm_cst1  4)  2)
                                                   ((= cm_cst1  5)  3)
                                                   ((= cm_cst1  6)  4)
                                                   ((= cm_cst1  7)  4)
                                                   ((= cm_cst1  8)  5)
                                                   ((= cm_cst1  9)  5)
                                                   ((= cm_cst1 10)  6)
                                                   ((= cm_cst1 11)  6)
                                                   ((> cm_cst1 11)  7)
                                          )  )
                                          13)
                                 )
                       cmdpfmr_2 (list (car cmdpf_10)
                                       (- (cadr cmdpf_10)
                                          (* cm_dis2
                                             (cond ((= cm_cst1  3)  1)
                                                   ((= cm_cst1  4)  2)
                                                   ((= cm_cst1  5)  3)
                                                   ((= cm_cst1  6)  4)
                                                   ((= cm_cst1  7)  4)
                                                   ((= cm_cst1  8)  5)
                                                   ((= cm_cst1  9)  5)
                                                   ((= cm_cst1 10)  6)
                                                   ((= cm_cst1 11)  6)
                                                   ((> cm_cst1 11)  7)
                                          )  )
                                          13)
                                 )

                 )
                 ;(getpoint "\n cmdpf_9" cmdpf_9)
                 ;(getpoint "\n cmdpfmu_1" cmdpfmu_1)
                 ;(getpoint "\n cmdpfmu_2" cmdpfmu_2)

                 (if (and cmdpfml_1 cmdpfmr_1) (command "line" "tan" cmdpfml_1 "tan" cmdpfmr_1 ""))
                 (if (and cmdpfml_2 cmdpfmr_2) (command "line" "tan" cmdpfml_2 "tan" cmdpfmr_2 ""))

          )     )
          (cond ((= cm_subv 1)
                 (if (and cmdpfmu_1 cmdpfmd_1) (command "line" "tan" cmdpfmu_1 "tan" cmdpfmd_1 ""))

                )
                ((and (= cm_subv 2)
                      (> cm_cst1 2) (> cm_cst2 0)
                      (> cm_cst3 0) (> cm_cst4 2))
                 (setq cmdpfmu_1 (list (+ (car cmdpf_9)
                                          (* cm_dis1
                                             (cond ((= cm_cst1  3)  1)
                                                   ((= cm_cst1  4)  1)
                                                   ((= cm_cst1  5)  1)
                                                   ((= cm_cst1  6)  2)
                                                   ((= cm_cst1  7)  2)
                                                   ((= cm_cst1  8)  2)
                                                   ((= cm_cst1  9)  3)
                                                   ((= cm_cst1 10)  3)
                                                   ((= cm_cst1 11)  3)
                                                   ((> cm_cst1 11)  4)
                                          )  )
                                          -13)
                                       (cadr cmdpf_9)
                                 )
                       cmdpfmd_1 (list (+ (car cmdpf_12)
                                          (* cm_dis1
                                             (cond ((= cm_cst1  3)  1)
                                                   ((= cm_cst1  4)  1)
                                                   ((= cm_cst1  5)  1)
                                                   ((= cm_cst1  6)  2)
                                                   ((= cm_cst1  7)  2)
                                                   ((= cm_cst1  8)  2)
                                                   ((= cm_cst1  9)  3)
                                                   ((= cm_cst1 10)  3)
                                                   ((= cm_cst1 11)  3)
                                                   ((> cm_cst1 11)  4)
                                          )  )
                                          -13)
                                       (cadr cmdpf_12)
                                 )

                       cmdpfmu_2 (list (+ (car cmdpf_9)
                                          (* cm_dis1
                                             (cond ((= cm_cst1  3)  1)
                                                   ((= cm_cst1  4)  2)
                                                   ((= cm_cst1  5)  3)
                                                   ((= cm_cst1  6)  4)
                                                   ((= cm_cst1  7)  4)
                                                   ((= cm_cst1  8)  5)
                                                   ((= cm_cst1  9)  5)
                                                   ((= cm_cst1 10)  6)
                                                   ((= cm_cst1 11)  6)
                                                   ((> cm_cst1 11)  7)
                                          )  )
                                          13)
                                       (cadr cmdpf_9)
                                 )
                       cmdpfmd_2 (list (+ (car cmdpf_12)
                                          (* cm_dis1
                                             (cond ((= cm_cst1  3)  1)
                                                   ((= cm_cst1  4)  2)
                                                   ((= cm_cst1  5)  3)
                                                   ((= cm_cst1  6)  4)
                                                   ((= cm_cst1  7)  4)
                                                   ((= cm_cst1  8)  5)
                                                   ((= cm_cst1  9)  5)
                                                   ((= cm_cst1 10)  6)
                                                   ((= cm_cst1 11)  6)
                                                   ((> cm_cst1 11)  7)
                                          )  )
                                          13)
                                       (cadr cmdpf_12)
                                 )

                 )
                 ;(getpoint "\n cmdpf_9" cmdpf_9)
                 ;(getpoint "\n cmdpfmu_1" cmdpfmu_1)
                 ;(getpoint "\n cmdpfmu_2" cmdpfmu_2)

                 (if (and cmdpfmu_1 cmdpfmd_1) (command "line" "tan" cmdpfmu_1 "tan" cmdpfmd_1 ""))
                 (if (and cmdpfmu_2 cmdpfmd_2) (command "line" "tan" cmdpfmu_2 "tan" cmdpfmd_2 ""))
                )

          )

          (setvar "aperture" cmd_stap)
          (setq cmdpfmu_1 nil cmdpfmu_2 nil cmdpfml_1 nil cmdpfml_2 nil
                cmdpfmr_1 nil cmdpfmr_2 nil cmdpfmd_1 nil cmdpfmd_2 nil)

          (if (and (= cm_sub2 1) cmdpf_9 cmdpf_10 cmdpf_11 cmdpf_12)
            (progn
              (setq cmdpfx_1 (list (car cmdpf_9)  (- (cadr cmdpf_9)  13))
                    cmdpfx_2 (list (car cmdpf_11) (+ (cadr cmdpf_11) 13))
                    cmdpfx_3 (list (- (car cmdpf_10) 13) (cadr cmdpf_10))
                    cmdpfx_4 (list (+ (car cmdpf_12) 13) (cadr cmdpf_12)))
              (setq cmd_stap (getvar "aperture"))
              (setvar "aperture" 1)
              (command "line" "tan" cmdpfx_1 "tan" cmdpfx_2 "")
              (command "line" "tan" cmdpfx_3 "tan" cmdpfx_4 "")
              (setvar "aperture" cmd_stap)
          ) )

         ;(if (and (= cm_sub3 1)  cm_subh
         ;  (progn                cm_subv

      ) )
      (setq cmdpfu_1 nil cmdpfu_2 nil)

      ; cm_sub0 ; cm_sub1 ; cm_sub2 ; cm_sub3 ; cm_subh ; cm_subv
      ;;(getpoint "\n cmdpf_12" cmdpf_12)
      ;    dim line layer group
      (setq cmdpf_13 (list (- (car cmav_p1)  (/ cm_wid 2.0))
                           (+ (cadr cmav_p1) (* cusc 1.666666666)))
            cmdpf_14 (list (car cmdpf_13) (+ (cadr cmdpf_13) (* cusc 5.0)))
            cmdpf_15 (list (+ (car cmav_p1)  (/ cm_wid 2.0))
                           (+ (cadr cmav_p1) (* cusc 1.666666666)))
            cmdpf_16 (list (car cmdpf_15) (+ (cadr cmdpf_15) (* cusc 5.0)))
            cmdpf_17 (list (- (car cmdpf_14) (* cusc 1.666666666))
                           (cadr cmdpf_14))
            cmdpf_18 (list (+ (car cmdpf_16) (* cusc 1.666666666))
                           (cadr cmdpf_16))
            cmdpf_19 (list (car cmdpf_14) (+ (cadr cmdpf_14) (* cusc 1.666666666)))
            cmdpf_20 (list (car cmdpf_16) (+ (cadr cmdpf_16) (* cusc 1.666666666)))
            cmdpf_21 (list (+ (car cmdpf_19) (/ cm_wid 2.0)) (+ (cadr cmdpf_19) (/ cusc 1.5)))
            cmdpf_22 (list (+ (car  cmdpf_2) (* cusc 3))
                              (cadr cmdpf_2))
            cmdpf_23 (list (car cmdpf_22) (- (cadr cmdpf_22) cm_dep))
            cmdpf_24 (list (+ (car cmdpf_22) (* cusc 5.0)) (cadr cmdpf_22))
            cmdpf_25 (list (+ (car cmdpf_23) (* cusc 5.0)) (cadr cmdpf_23))
            cmdpf_26 (list (car cmdpf_24) (+ (cadr cmdpf_24) (* cusc 1.666666666)))
            cmdpf_27 (list (+ (car cmdpf_24) (* cusc 1.666666666)) (cadr cmdpf_24))
            cmdpf_28 (list (car cmdpf_25) (- (cadr cmdpf_25) (* cusc 1.666666666)))
            cmdpf_29 (list (+ (car cmdpf_25) (* cusc 1.666666666)) (cadr cmdpf_25))
            cmdpf_30 (list (- (car cmdpf_24)  (* cusc 1.5))
                           (- (cadr cmdpf_24) (/ cm_dep 2.0)))
      )
      ;                          cmdpf_21
      ;         cmdpf_19 +       +       + cmdpf_20
      ;                  |               |
      ;     cmdpf_17 +---+---------------+---+ cmdpf_18
      ;                  | cmdpf_14      | cmdpf_16
      ;         cmdpf_13 +               + cmdpf_15
      ;                          + cmav_p1
      ;
      ;                                  cmdpf_26
      ;                                  +
      ;          cmdpf_22       cmdpf_24 |    cmdpf_27
      ;                  +---------------+---+
      ;                                  |
      ;          cmdpf_23       cmdpf_25 |
      ;                                  |
      ;                  +---------------+---+ cmdpf_29
      ;                                  |
      ;                                  +
      ;                                  cmdpf_28
      ;    dim line layer group

      (setlayer "C21")
      (command "layer" "s" "tex" "")
      (command "line" cmdpf_13 cmdpf_19 ""
               "line" cmdpf_15 cmdpf_20 ""
               "line" cmdpf_17 cmdpf_18 ""
               "circle" cmdpf_14 (* cusc 0.433333)
               "circle" cmdpf_16 (* cusc 0.433333)
      )
      (command "text" "c" cmdpf_21 (* cusc 3) "0" (rtos cm_wid 2 0))
      (command "line" cmdpf_22 cmdpf_27 ""
               "line" cmdpf_23 cmdpf_29 ""
               "line" cmdpf_26 cmdpf_28 ""
               "circle" cmdpf_24 (* cusc 0.433333)
               "circle" cmdpf_25 (* cusc 0.433333)
      )
      (command "text" "c" cmdpf_30 (* cusc 3) "90" (rtos cm_dep 2 0))

    )
    (progn
      (setq cmdpf_1 (list (car cmav_p1) (- (cadr cmav_p1) (/ cm_dep 2))))
      (setq cmdpf_2 (list (car cmav_p1) (- (cadr cmav_p1) 60)))

      (setlayer "C12")
      (command "circle" cmdpf_1 "d" cm_dep)
      (setlayer "C02")
      (command "circle" cmdpf_1 "d" (- cm_dep 50))
      (if (> cm_cst4 0) ;
        (progn
          (command "circle" cmdpf_2 "13")
          (command "array"  "L" "" "P" cmdpf_1 cm_cst4 "360" "Y")
      ) )
      ;    dim line layer group
      (setq cmdpf_13 (list (- (car cmav_p1)  (/ cm_wid 2.0))
                           (+ (cadr cmav_p1) (* cusc 1.666666666)))
            cmdpf_14 (list (car cmdpf_13) (+ (cadr cmdpf_13) (* cusc 5.0)))
            cmdpf_15 (list (+ (car cmav_p1)  (/ cm_wid 2.0))
                           (+ (cadr cmav_p1) (* cusc 1.666666666)))
            cmdpf_16 (list (car cmdpf_15) (+ (cadr cmdpf_15) (* cusc 5.0)))
            cmdpf_17 (list (- (car cmdpf_14) (* cusc 1.666666666))
                           (cadr cmdpf_14))
            cmdpf_18 (list (+ (car cmdpf_16) (* cusc 1.666666666))
                           (cadr cmdpf_16))
            cmdpf_19 (list (car cmdpf_14) (+ (cadr cmdpf_14) (* cusc 1.666666666)))
            cmdpf_20 (list (car cmdpf_16) (+ (cadr cmdpf_16) (* cusc 1.666666666)))
            cmdpf_21 (list (+ (car cmdpf_19) (/ cm_wid 2.0)) (+ (cadr cmdpf_19) (/ cusc 1.5)))
            cmdpf_22 (list (+ (car  cmav_p1) (* cm_wid 0.5) (* cusc 3))
                              (cadr cmav_p1))
            cmdpf_23 (list (car cmdpf_22) (- (cadr cmdpf_22) cm_dep))
            cmdpf_24 (list (+ (car cmdpf_22) (* cusc 5.0)) (cadr cmdpf_22))
            cmdpf_25 (list (+ (car cmdpf_23) (* cusc 5.0)) (cadr cmdpf_23))
            cmdpf_26 (list (car cmdpf_24) (+ (cadr cmdpf_24) (* cusc 1.666666666)))
            cmdpf_27 (list (+ (car cmdpf_24) (* cusc 1.666666666)) (cadr cmdpf_24))
            cmdpf_28 (list (car cmdpf_25) (- (cadr cmdpf_25) (* cusc 1.666666666)))
            cmdpf_29 (list (+ (car cmdpf_25) (* cusc 1.666666666)) (cadr cmdpf_25))
            cmdpf_30 (list (- (car cmdpf_24)  (* cusc 1.5))
                           (- (cadr cmdpf_24) (/ cm_dep 2.0)))
      )
      ;                          cmdpf_21
      ;         cmdpf_19 +       +       + cmdpf_20
      ;                  |               |
      ;     cmdpf_17 +---+---------------+---+ cmdpf_18
      ;                  | cmdpf_14      | cmdpf_16
      ;         cmdpf_13 +               + cmdpf_15
      ;                          + cmav_p1
      ;
      ;                                  cmdpf_26
      ;                                  +
      ;          cmdpf_22       cmdpf_24 |    cmdpf_27
      ;                  +---------------+---+
      ;                                  |
      ;          cmdpf_23       cmdpf_25 |
      ;                                  |
      ;                  +---------------+---+ cmdpf_29
      ;                                  |
      ;                                  +
      ;                                  cmdpf_28
      ;    dim line layer group
      (setlayer "C21")
      (command "layer" "s" "tex" "")
      (command "line" cmdpf_13 cmdpf_19 ""
               "line" cmdpf_15 cmdpf_20 ""
               "line" cmdpf_17 cmdpf_18 ""
               "circle" cmdpf_14 (* cusc 0.433333)
               "circle" cmdpf_16 (* cusc 0.433333)
      )
      (command "text" "c" cmdpf_21 (* cusc 3) "0" (rtos cm_wid 2 0))
      (command "line" cmdpf_22 cmdpf_27 ""
               "line" cmdpf_23 cmdpf_29 ""
               "line" cmdpf_26 cmdpf_28 ""
               "circle" cmdpf_24 (* cusc 0.433333)
               "circle" cmdpf_25 (* cusc 0.433333)
      )
      (command "text" "c" cmdpf_30 (* cusc 3) "90" (rtos cm_dep 2 0))
  ) )
  ; ;;;;;;;;;;;;;;;;;;;;
  ; ; Steel bar draw. ;;
  ; ;;;;;;;;;;;;;;;;;;;;
  ; //; Hsteel width    cm_hbx
  ; //; Hsteel depth    cm_hby
  ; //; Hsteel wb       cm_hly
  ; //; Hsteel pl       cm_hlx
  ;  cmdpf_1 +---------------+ cmdpf_2
  ; cmdpf_12 +------+ +------+ cmdpf_3
  ;        cmdpf_11 | | cmdpf_4
  ;                 | |
  ;                 | |
  ;        cmdpf_10 | | cmdpf_5
  ;  cmdpf_9 +------+ +------+ cmdpf_6
  ;  cmdpf_8 +---------------+ cmdpf_7
  ;  (getpoint "\n cmav_p1 "   cmav_p1)
  (if (and (/= cm_hbx 0) (/= cm_hby 0) (/= cm_hly 0) (/= cm_hlx 0))
    (progn
      (setq cmdpf_1  (list (- (car cmav_p1)  (/ cm_hbx 2.0))
                           (- (cadr cmav_p1) (- (/ cm_dep 2.0) (/ cm_hby 2.0))))
            cmdpf_2  (polar cmdpf_1  (dtr   0) cm_hbx)
            cmdpf_3  (polar cmdpf_2  (dtr 270) cm_hly)
            cmdpf_4  (polar cmdpf_3  (dtr 180) (- (/ cm_hbx 2.0) (/ cm_hlx 2.0)))
            cmdpf_5  (polar cmdpf_4  (dtr 270) (- cm_hby cm_hly cm_hly))
            cmdpf_6  (polar cmdpf_5  (dtr   0) (- (/ cm_hbx 2.0) (/ cm_hlx 2.0)))
            cmdpf_7  (polar cmdpf_6  (dtr 270) cm_hly)
            cmdpf_8  (polar cmdpf_7  (dtr 180) cm_hbx)
            cmdpf_9  (polar cmdpf_8  (dtr  90) cm_hly)
            cmdpf_10 (polar cmdpf_9  (dtr   0) (- (/ cm_hbx 2.0) (/ cm_hlx 2.0)))
            cmdpf_11 (polar cmdpf_10 (dtr  90) (- cm_hby cm_hly cm_hly))
            cmdpf_12 (polar cmdpf_11 (dtr 180) (- (/ cm_hbx 2.0) (/ cm_hlx 2.0)))
      )
      (setlayer "C02")
      (command "pline" cmdpf_1 cmdpf_2 cmdpf_3 cmdpf_4  cmdpf_5  cmdpf_6
                       cmdpf_7 cmdpf_8 cmdpf_9 cmdpf_10 cmdpf_11 cmdpf_12 "c")
  ) )
  (princ)
)
