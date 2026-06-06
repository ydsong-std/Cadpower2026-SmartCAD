
(defun C:Angle_Draw (/ dcl_id2)
  (cadpl)
  (print ">> Angle Draw")
  (lisp_init)
  (setq dcl_id2 (load_dialog "angle"))
  (if (not(new_dialog "angle" dcl_id2))(exit))
  (init_1)
  (read2_dfs)
  (def0_value)
  (gray2)
  (action2_tiles)
  (unload_dialog dcl_id2)
  (lisp_reco)
  (princ)
)

;;;Display list_box
  (defun read2_dfs(); (/ a s_list s_ht s_tk1 s_wd cnt )
    (setq s_list '() s_ht '() s_tk1 '() s_wd '() cnt 0)
    (if (setq f (open (setq ff(strcat cadp_path "\\l_steel.dat")) "r"))
      (progn
        (while (setq a (read-line f))
          (if (> cnt 0)
             (progn
                (setq s_list (cons (substr a 11 15) s_list))
                (setq s_ht (cons (substr a 11 5) s_ht))
                (setq s_tk1(cons (substr a 21 5) s_tk1))
                (setq s_wd (cons (substr a 16 5) s_wd))
             )
          )
          (setq cnt (1+ cnt))
        )
        (close f)
        (cadp_box "s_list" s_list)
      )
    )
  )
  ;;

;;Display angle size, when Axis angle is "OFF" or Axis angle is "ON"
;;
(defun axis_sw () ;;axis_switch
   (if (= xy "0")
      (progn
          (set_tile "width"  (itoa(setq h (atoi(nth (atoi s_num) s_ht)))))
          (set_tile "flange" (rtos(setq ft(atof(nth (atoi s_num) s_tk1))) 2 2))

      )
      (progn
          (set_tile "width"  (itoa(setq h (atoi(nth (atoi s_num) s_wd)))))
          (set_tile "flange" (rtos(setq ft(atof(nth (atoi s_num) s_tk1))) 2 2))
      )
   )  ;;end if
)



;;
;;Assign Default Value
;;
(defun def0_value ()
   (set_tile "bt_wd"           (setq bw_sw "bolt"))
   (set_tile "axis"            (setq xy "0"))
   (set_tile "st_gab"     (itoa(setq ee2 100)))
   (set_tile "gab_end"    (itoa(setq ee3 100)))
   (set_tile "edge"       (itoa(setq k_bge 40)))
   (set_tile "pit#1"      (itoa(setq k_dpl 200)))

) ;;;end action_tile definition

;;
;;Expression of action tiles
(defun action2_tiles (/ what_next)
   (action_tile "s_list"  "(setq s_num $value)(axis_sw)")
   (action_tile "width"   "(setq h     (atoi $value))")
   (action_tile "flange"  "(setq ft    (atof $value))")
   (action_tile "filler"  "(setq k_a_fipi0  (atoi $value))")
   (action_tile "axis"    "(setq xy    $value)(axis_sw)")
   (action_tile "st_gab"  "(setq ee2   (atoi $value))")
   (action_tile "gab_end" "(setq ee3   (atoi $value))")
   (action_tile "help"    "(help_sld \"cadph(angle)\")")

   (setq what_next (start_dialog))
   (if (= what_next 0) (done_dialog)
      (progn
         (done_dialog)
         (ang_iad)
      )
   )  ;;;end if
)
;;
;;Becomming gray weld assembly , when Member_value has any value
;;
(defun gray2 ()
  (action_tile "memb_2"  "(setq k_qua   (atoi $value))")
  (action_tile "edge"    "(setq k_bge   (atoi $value))")
  (action_tile "pit#1"   "(setq K_dpl   (atoi $value))")
)


(defun init_1 ()
   (setq k_bge nil well nil k_dpl nil s_num nil)
   (if h (set_tile "width"  (rtos  h)))
   (if ft(set_tile "flange" (rtos ft 2 2)))
   (if (= memb nil) (setq memb "0"))
   (set_tile "mem" memb)
   (if k_a_fipi0 (set_tile "filler" (itoa k_a_fipi0))
                 (set_tile "filler" (itoa(setq k_a_fipi0 200))))
   (if k_qua(set_tile "memb_2" (itoa k_qua))
            (set_tile "memb_2" (itoa(setq k_qua 3))))
)

 (defun ang_iad (/ h1 qu quh)

   (setq dsc (getvar "dimscale"))
   (setq hl (/ (- h ft) 2.0))
   (setq hr (+ hl ft))
   (setq ee2 (+ ee2 (* 0.6 dsc)))
   (setq ee3 (+ ee3 (* 0.6 dsc)))
   (princ "\nk_qua=")(princ k_qua)
   (if (/= k_qua nil)
      (progn (setq qu (fix (- k_qua 1)))
         (setq guh (+ (* k_bge 2) (* qu k_dpl))))
   );;end if

   (setq b 3)
   (setq osm (getvar "osmode"))
   (while b  ;;1-1
      (setvar "osmode" 32)
      (setq p11 (getpoint "\n첫번째 점: "))(terpri)
      (if (/= p11 nil)
         (setq p12 (getpoint p11 "두번째 점: "))(terpri)
      )
      (setvar "osmode" 0)
      (if (= p12 nil) (setq p11 nil)) ;;end if
      (ang_1)
     (setq h1 h)
     (setq ft1 ft)
     (setq xy1 xy)
     (setq yn1 yn)
     (setq dpl1 k_dpl)
     (setq bge1 k_bge)
   ) ;;loop exit (end while :1-1)
);;end definition
(defun ang_1 (/ a e1 alc1 alc2 p1 p2 p3 p4 p5 p6 fp1 fp2
                u01 u02 u03 u11 u12 u13 fqu fqua fip)
      (if (/= p11 nil);;2-1
         (progn
            (setq a (angle p11 p12))
            (setq e1 (* 2.5 dsc));(* h 0.90))
            (setq alc1 (polar p11 (+ a (dtr 180)) e1))
            (setq alc2 (polar p12 (+ a (dtr 0)) e1))
            (setq p1 (polar p11 (+ a (dtr 0)) ee2))
            (setq p2 (polar p12 (+ a (dtr 180)) ee3))
            (setq p3 (polar p1  (+ a (dtr 90)) hr))
            (setq p4 (polar p2  (+ a (dtr 90)) hr))
            (setq p5 (polar p1  (- a (dtr 90)) hl))
            (setq p6 (polar p2  (- a (dtr 90)) hl))
            (setq fp1 (polar p3 (- a (dtr 90)) ft))
            (setq fp2 (polar p4 (- a (dtr 90)) ft))
            (setlayer "C31")
            (command "line" alc1 alc2 ""
                     "line" p3 p4 p6 p5 p3 ""
                     "line" fp1 fp2 "")
            (if (= xy "1") (command "change" "l" "" "prop" "la" "0" ""))
            (if (and (= k_qua nil) (/= well nil))
               (setq guh well))
            (if (or (/= k_qua nil) (/= well nil));;2-2
               (progn
                  (setq u01 (polar p1 (+ a (dtr 0)) guh))
                  (setq u02 (polar u01 (+ a (dtr 90)) hr))
                  (setq u03 (polar u01 (+ a (dtr -90)) hl))
                  (setq u11 (polar p2 (+ a (dtr 180)) guh))
                  (setq u12 (polar u11 (+ a (dtr 90)) hr))
                  (setq u13 (polar u11 (+ a (dtr -90)) hl))
                  (command "line" u02 u03 "" "line" u12 u13 "")
                  (if (/= k_qua nil)
                     (progn
                        (bolt_in p1 k_bge k_qua k_dpl)
                        (bolt_in u11 k_bge k_qua k_dpl))
                  );;end if
                  (if (/= k_a_fipi0 nil);;2-3
                     (progn
                        (setq fqu (fix (/ (distance u01 u11) k_a_fipi0)))
                        (setq k_a_fipi0_s (/ (distance u01 u11) (+ fqu 1.0)))
                        (setq fqua fqu) (- fqu 1)
                        (setq fip (polar u01 (+ a (dtr 90)) (/ ft 2.0)))
                        (filler_in fip k_a_fipi0_s h fqua)
                     )
                  ) ;;end if(2-3)
               )
            );;end if(2-2)
         )
         (setq b nil)  ;;if else
      ) ;;end if(2-1)
)
(princ)