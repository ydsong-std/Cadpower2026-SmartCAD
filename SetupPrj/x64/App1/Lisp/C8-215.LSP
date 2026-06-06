;; 3D Door Change

(defun c:3d_dch ()
   (defun dch_main ( / 3dr_lst 3dr_hnd ch_dr ch_hd1 elist1 ename1 elist2
                       flag dr_nme hd_nme dr hd)
      (setq ch_dr T)
      (while ch_dr
         (setq ch_dr (entsel "\n변경할 문 선택: "))
         (if ch_dr
            (progn
               (setq ch_hd1 (entsel "\n손잡이 변경할 문 선택: "))
               (setq elist1 (entget (car ch_dr)))
               (setq ename1 (cdr (assoc 0 elist1)))
               (setq dr (strcase (cdr (assoc 2 elist1)) T))
               (if ch_hd1
                  (setq elist2 (entget (car ch_hd1))
                        hd (strcase (cdr (assoc 2 elist2)) T)
                  )
               )
               (if (equal ename1 "INSERT")
                  (setq flag (run_dch dr hd))
                  (alert "Selected entity is not BLOCK")
               )
               (if flag
                  (progn
                     (setq dr_nme (strcat cadp_path "\\libr\\door\\" @c_dr))
                     (command "insert" dr_nme "0,0" 1 1 0)
                     (command "erase" (entlast) "")
                     (setq elist1 (subst (cons 2 @c_dr)
                                         (assoc 2 elist1) elist1))
                     (entmod elist1)
                     (if (and elist2 (equal (cdr (assoc 0 elist2)) "INSERT"))
                        (progn
                           (setq hd_nme (strcat cadp_path
                                                "\\libr\\door\\" @c_hd))
                           (command "insert" hd_nme  "0,0" 1 1 0)
                           (command "erase" (entlast) "")
                           (setq elist2 (subst (cons 2 @c_hd)
                                               (assoc 2 elist2) elist2))
                           (entmod elist2)
                        )
                     )
                  )
               ) ; end if - flag
            )
         )
      ) ; end while
   )

   (defun run_dch (dr hd / flag)
      (if (not (new_dialog "dty" dch_id)) (exit))
      (setq 3dr_lst '("3dr0" "3dr1" "3dr2" "3dr3" "3dr4" "3dr5"
                      "3dr6" "3dr7" "3dr8" "3dr9" "3dr10" "3dr11"))
      (setq 3dr_hnd '("3dh0" "3dh1" "3dh2" "3dh3" "3dh4" "3dh5"
                      "3dh6" "3dh7"))
      (foreach n 3dr_lst (sld_image n (strcat "cadp5(" n ")")))
      (foreach n 3dr_hnd (sld_image n (strcat "cadp5(" n ")")))
      (if (not hd)
         (if @c_hd
            (setq hd @c_hd)
            (setq hd "3dh0")
         )
      )
      (setq t_dr dr t_hd hd)
      (mode_tile dr 4)
      (mode_tile hd 4)
      (foreach n 3dr_lst (action_tile n "(mode_tile dr 4)
                              (setq dr $key)(mode_tile dr 4)"))
      (foreach n 3dr_hnd (action_tile n "(mode_tile hd 4)
                              (setq hd $key)(mode_tile hd 4)"))
      (if (= (start_dialog) 1)
         (setq flag T @c_dr dr @c_hd hd)
         (setq flag nil @c_dr t_dr @c_hd t_hd)
      )
      flag
   )

   (cadpl)
   (lisp_init)
   (print ">> 3D Door Change")
   (setq dch_id (load_dialog "3dr.dcl"))
   (if (< dch_id 0) (exit))
   (command "ucs" "w")
   (dch_main)
   (unload_dialog dch_id)
   (command "ucs" "w")
   (lisp_reco)
   (princ)
)