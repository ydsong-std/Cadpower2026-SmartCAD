;;-------------------------------------------------------------------------;;
;; Box draw command - normal / double / triangle style
;; 1993 11. 15 => 11. 17
;; REVISION    => 1994 2. 8

(defun c:BOX_DRAW ()
   ;; main function
   (defun db_1 ()
     (mode_tile dbox_key 4)
     (setq dbox_key $key)
     (mode_tile dbox_key 4)
     (make_grey)
   )
   (defun dbox_main ( / inside)
     (setq dbox_id (load_dialog "dbox.dcl"))
     (if (< dbox_id 0) (exit))
     (setq cu_ola (getvar "clayer"))
     (setq inside "inside")
     (setq s_draw "s_draw")
        (if (not (new_dialog "dbox" dbox_id))
           (exit)
        )
        (dbox_dft)
        (action_tile "normal"   "(db_1)")
        (action_tile "double"   "(db_1)")
        (action_tile "triangle" "(db_1)")
        (action_tile "leng"    "(setq input $key)")
        (action_tile "corner"  "(setq input $key)")
        (action_tile "cubic"   "(setq input $key)")
        (action_tile "pl_draw" "(setq draw_mth $key)(mode_tile inside 0)")
        (action_tile "l_draw"  "(setq draw_mth $key)(mode_tile inside 0)")
        (action_tile "s_draw"  "(setq draw_mth $key)(mode_tile inside 1)")
        (action_tile "one"     "(setq ins_line $key)")
        (action_tile "two"     "(setq ins_line $key)")
        (action_tile "none"    "(setq ins_line $key)")
        (action_tile "ro_ang"  "(setq ro_ang  $value)")
        (action_tile "dbox_lay" "(dbox_layer)")
        (action_tile "help"    "(help_sld \"cadph(dbox)\")")
        (setq wh_next (start_dialog))
        (if (= wh_next 1)
           (progn
              (make_clayer dbox_lay)
              (while (/= wh_next 3) (dbox_draw))
              (setvar "clayer" cu_ola)
           )
        ) ; end if
   ) ; end dbox_main ()
   (defun dbox_layer()
     (setq dbox_lay (car (get_layer "LAYER" dbox_lay "S")))
     (set_tile "lay_txt" dbox_lay)
   )
   ;;----------------------------------------------------------------------;;
   ;; For the first time, display the last list.

   (defun dbox_dft ()
      (sld_image "normal"   "cadp3(normal)")
      (sld_image "double"   "cadp1(double)")
      (sld_image "triangle" "cadp3(triangle)")
      (if input
         (set_tile input "1")
         (set_tile (setq input "leng") "1")
      )
      (if draw_mth
         (progn
            (set_tile draw_mth "1")
            (if (= draw_mth "s_draw")
               (mode_tile inside 1)
            )
         )
         (set_tile (setq draw_mth "pl_draw") "1")
      )
      (if ins_line
         (set_tile ins_line "1")
         (set_tile (setq ins_line "none") "1")
      )
      (if ro_ang
         (set_tile "ro_ang" ro_ang)
         (set_tile "ro_ang" (setq ro_ang "1"))
      )
      (if dbox_key
         (mode_tile dbox_key 4)
         (mode_tile (setq dbox_key "normal") 4)
      )
      (if (not dbox_lay) (setq dbox_lay cu_ola))
      (set_tile "lay_txt" dbox_lay)
      (make_grey)
   ) ; end dbox_dft ()

   ;;----------------------------------------------------------------------;;

   (defun make_grey ()
      (cond
         ((= dbox_key "normal")
            (mode_tile inside 0)
            (mode_tile s_draw 0)
         )
         ((= dbox_key "double")
            (mode_tile inside 0)
            (mode_tile s_draw 1)
            (if (= draw_mth "s_draw")
               (set_tile (setq draw_mth "pl_draw") "1")
            )
         )
         ((= dbox_key "triangle")
            (mode_tile inside 1)
            (mode_tile s_draw 0)
         )
      ) ; end cond
      (if (= draw_mth "s_draw")
         (mode_tile inside 1)
      )
   ) ; end make_grey ()
   ;;----------------------------------------------------------------------;;
   ;; The main function.

   (defun dbox_draw ( / echo pt_list ipt_list)
      (if (= dbox_key "triangle")
         (progn
            (setq pt_list (car (dbox_point)))
            (if (car pt_list)
               (triangle pt_list)
               (setq wh_next 3)
            )
         )
         (progn
            (setq echo     (dbox_point))
            (setq pt_list  (car echo))
            (setq ipt_list (cadr echo))
            (if (car pt_list)
               (normal pt_list ipt_list)
               (setq wh_next 3)
            )
         )
      ) ; end if
   ) ; end dbox_draw ()

   ;;----------------------------------------------------------------------;;
   ;; Get point from user input.

   (defun dbox_point ( / pt1 pt2 pt3 pt4 len wid ss_del pt_list ipt_list echo
                         ipt1 ipt2 ipt3 ipt4)
      (setq pt1 (getpoint "\n박스 위치: "))
      (if pt1
         (progn
            (cond
               ((= input "leng")
                  (setq len (getdist pt1 "\n길이: "))
                  (command "line" pt1 (polar pt1 0 len) "")
                  (setq ss_del (entlast))
                  (setq wid (getdist pt1 "\n폭: "))
                  (if (not (numberp wid))
                     (setq wid len)
                  )
                  (setq pt2 (polar pt1 0  len))
                  (setq pt3 (polar pt2 (dtr 90) wid))
                  (setq pt4 (polar pt1 (dtr 90) wid))
                  (command "erase" ss_del "")
                  (if (= dbox_key "double")
                     (progn
                        (setq cen_pt (polar pt1 (angle pt1 pt3)
                                            (/ (distance pt1 pt3) 2)))
                        (setq len (getdist cen_pt "\n내부 박스 길이: "))
                        (command "line" cen_pt (polar cen_pt (dtr 0) len) "")
                        (setq ss_del (ssadd (entlast)))
                        (setq wid (getdist cen_pt "\n폭: "))
                        (if (not (numberp wid))
                           (setq wid len)
                        )
                        (setq ipt1 (polar (polar cen_pt (dtr 180) (/ len 2))
                                          (dtr 270) (/ wid 2)))
                        (setq ipt2 (polar ipt1   (dtr 0)   len))
                        (setq ipt3 (polar ipt2   (dtr 90)  wid))
                        (setq ipt4 (polar ipt1   (dtr 90)  wid))
                        (command "erase" ss_del "")
                     )
                  )
               ) ; end - leng
               ((= input "corner")
                  (setq pt3 (getcorner pt1 "\n박스 다음 코너: "))
                  (setq pt2 (list (car pt3) (cadr pt1)))
                  (setq pt4 (list (car pt1) (cadr pt3)))
                  (if (= dbox_key "double")
                     (progn
                        (setq cen_pt (polar pt1 (angle pt1 pt3)
                                            (/ (distance pt1 pt3) 2)))
                        (setq ipt3 (getcorner cen_pt
                                          "\n내부 박스 다음 코너: "))
                        (setq len (distance cen_pt (list (car ipt3) (cadr cen_pt))))
                        (setq wid (distance cen_pt (list (car cen_pt) (cadr ipt3))))
                        (setq ipt1 (polar (polar cen_pt (dtr 180) (/ len 2))
                                          (dtr 270) (/ wid 2)))
                        (setq ipt2 (polar ipt1   (dtr 0)   len))
                        (setq ipt3 (polar ipt2   (dtr 90)  wid))
                        (setq ipt4 (polar ipt1   (dtr 90)  wid))
                     )
                  )
               ) ; end - corner
               ((= input "cubic")
                  (setq len (getdist pt1 "\n길이: "))
                  (setq pt2 (polar pt1 (dtr 0)  len))
                  (setq pt3 (polar pt2 (dtr 90) len))
                  (setq pt4 (polar pt1 (dtr 90) len))
                  (if (= dbox_key "double")
                     (progn
                        (setq cen_pt (polar pt1 (angle pt1 pt3)
                                            (/ (distance pt1 pt3) 2)))
                        (setq len  (getdist cen_pt "\n내부 박스 길이: "))
                        (setq ipt1 (polar (polar cen_pt (dtr 180) (/ len 2))
                                          (dtr 270) (/ len 2)))
                        (setq ipt2 (polar ipt1   (dtr 0)   len))
                        (setq ipt3 (polar ipt2   (dtr 90)  len))
                        (setq ipt4 (polar ipt1   (dtr 90)  len))
                     )
                  )
               ) ; end - cubic
            ) ; end cond
            (setq pt_list  (list pt1 pt2 pt3 pt4))
            (setq ipt_list (list ipt1 ipt2 ipt3 ipt4))
         ) ; end progn
         (setq pt_list nil ipt_list nil)
      ) ; end if - pt1
      (setq echo (list pt_list ipt_list))
      echo
   ) ; end dbox_point ()

   ;;----------------------------------------------------------------------;;
   ;; Draw single rectangle - normal style

   (defun normal (pt_list ipt_list / pt1 pt2 pt3 pt4 inp ss)
      (setq pt1 (nth 0 pt_list))
      (setq pt3 (nth 2 pt_list))
      (setq pt2 (nth 1 pt_list))
      (setq pt4 (nth 3 pt_list))
      (cond
         ((= draw_mth "pl_draw")
            (if (numberp p_wid)
               (setq inp (getreal (strcat "\nPline width <" (rtos p_wid 2 0)">: ")))
               (setq p_wid 0.0
                     inp (getreal "\nPline width <0.0>: "))
            )
            (if (numberp inp)
               (setq p_wid inp)
            )
            (command "pline" pt1 "w" p_wid "" pt2 pt3 pt4 "c")
            (setq ss (ssget "l"))
         )
         ((= draw_mth "l_draw")
            (command "line" pt1 pt2 pt3 pt4 "c")
            (setq ss (ssget "w" pt1 pt3))
         )
         ((= draw_mth "s_draw")
            (command "solid" pt1 pt2 pt4 pt3 "")
            (setq ss (ssget "l"))
         )
      ) ; end cond
      (if (= dbox_key "normal")
         (progn
            (if (/= ins_line "none")
               (progn
                  (command "line" pt1 pt3 "")
                  (setq ss (ssadd (entlast) ss))
                  (if (= ins_line "two")
                     (progn
                        (command "line" pt2 pt4 "")
                        (setq ss (ssadd (entlast) ss))
                     )
                  ) ; end if
               )
            ) ; end if
            (if (= ro_ang "1")
               (progn
                  (princ "\n각도: ")
                  (command "rotate" ss "" pt1 pause)
               )
            )
         ) ; end progn
         (double ipt_list ss pt1)
      ) ; end if
   ) ; end normal ()

   ;;----------------------------------------------------------------------;;
   ;; Draw double rectangle - double style

   (defun double (ipt_list ss pt1 / ipt1 ipt2 ipt3 ipt4 inp iss)
      (setq ipt1 (nth 0 ipt_list))
      (setq ipt3 (nth 2 ipt_list))
      (setq ipt2 (nth 1 ipt_list))
      (setq ipt4 (nth 3 ipt_list))
      (if pl_draw
         (progn
            (if (numberp p_wid)
               (setq inp (getreal (strcat "\nInside pline width <" (rtos p_wid 2 0)">: ")))
               (setq p_wid 0.0
                     inp (getreal "\nPline width <0.0>: "))
            )
            (if (numberp inp)
               (setq p_wid inp)
            )
            (command "pline" ipt1 "w" p_wid "" ipt2 ipt3 ipt4 "c")
            (setq iss (ssget "l"))
         )
         (progn
            (command "line" ipt1 ipt2 ipt3 ipt4 "c")
            (setq iss (ssget "w" ipt1 ipt3))
         )
      )
      (if (/= ins_line "none")
         (progn
            (command "line" ipt1 ipt3 "")
            (setq iss (ssadd (entlast) iss))
            (if (= ins_line "two")
               (progn
                  (command "line" ipt2 ipt4 "")
                  (setq iss (ssadd (entlast) iss))
               )
            ) ; end if
         )
      ) ; end if
      (if (= ro_ang "1")
         (progn
            (princ "\n각도: ")
            (command "rotate" ss iss "" pt1 pause)
         )
      )
   ) ; end double ()

   ;;----------------------------------------------------------------------;;
   ;; Draw single triangle - triangle style

   (defun triangle ( pt_list / pt1 pt2 pt3 pt4 ss)
      (setq pt1 (nth 0 pt_list))
      (setq pt2 (nth 1 pt_list))
      (setq pt3 (nth 2 pt_list))
      (setq pt4 (polar pt3 (angle pt2 pt1) (/ (distance pt1 pt2) 2)))
      (cond
         ((= draw_mth "pl_draw")
            (if (numberp p_wid)
               (setq inp (getreal (strcat "\nPline width <" (rtos p_wid 2 0)">: ")))
               (setq p_wid 0.0
                     inp (getreal "\nPline width<0.0>: "))
            )
            (if (numberp inp)
               (setq p_wid inp)
            )
            (command "pline" pt1 "w" p_wid "" pt2 pt4 "c")
            (setq ss (ssget "l"))
         )
         ((= draw_mth "l_draw")
            (command "line" pt1 pt2 pt4 "c")
            (setq ss (ssget "w" pt1 pt3))
         )
         ((= draw_mth "s_draw")
            (command "solid" pt1 pt2 pt4 pt4 "")
            (setq ss (ssget "l"))
         )
      ) ; end cond
      (if (= ro_ang "1")
         (progn
            (princ "\n각도 : ")
            (command "rotate" ss "" pt1 pause)
         )
      )
   ) ; end triangle ()

   ;;----------------------------------------------------------------------;;

   (cadpl)
   (print ">> Box draw")
   (lisp_init)
   (setvar "cmdecho" 0)
   (dbox_main)
   (unload_dialog dbox_id)
   (lisp_reco)
   (princ)
) ; end c:dbox ()
(princ)
