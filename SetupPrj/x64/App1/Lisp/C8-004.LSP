;; Aperture and pick box size control.
(defun c:APERTURE_PICKBOX()
   (defun apb_main ( / icon icon_lst)
      (setq apb_id (load_dialog "apb.dcl"))
      (if (not (new_dialog "apb" apb_id))(exit))
      (setq icon_lst '("1" "2" "3" "4" "5" "6" "7" "8" "9"))
      (foreach icon icon_lst (pickbox_draw icon (atoi icon)))
      ;; initialize dialogue box.
      (apb_dft)
      (foreach icon icon_lst
        (action_tile icon 
        "(mode_tile size 4)(setq size $key)(mode_tile size 4)(kim_size)"	;;	
        )
      )
      (action_tile "aa" "(setq pa_if  T)(mode_tile size 4)(apb_dft)")
      (action_tile "pp" "(setq pa_if  nil)(mode_tile size 4)(apb_dft)")
      (action_tile "help" "(help_sld \"cadph(apb)\")")
	  (if (= (start_dialog) 1)
	  {
 		(if pa_if
          (command "aperture" (atoi size) "")
          (command "pickbox" (atoi size) ""	)
		)
	 )
   )

   (defun kim_size ()
	(if pa_if
	  (setvar "APERTURE" (atoi size) )
	  (setvar "PICKBOX" (atoi size)) ;
	)
   )

   (defun apb_dft ()
	  (if pa_if
        (progn
           (set_tile "aa" "1")
           (mode_tile (setq size (itoa (getvar "aperture"))) 4)
        )
        (progn
           (set_tile "pp" "1")
           (mode_tile (setq size (itoa (getvar "pickbox"))) 4)
        )
      )
  )
  
   (cadpl)
   (print ">> Aperture & Pickbox")
   (setvar "cmdecho" 0)
   (apb_main)
   (unload_dialog apb_id)
   (princ)
)
;; apb.lsp
   (defun pickbox_draw (apb_key intsize)
     (setq x_pickbox (dimx_tile apb_key))
     (setq y_pickbox (dimy_tile apb_key))
     (setq x1 (- (/ x_pickbox 2) intsize))
     (setq x2 (+ (/ x_pickbox 2) intsize))
     (setq y1 (- (/ y_pickbox 2) intsize))
     (setq y2 (+ (/ y_pickbox 2) intsize))
     (start_image apb_key)
     (fill_image 0 0 x_pickbox y_pickbox -2)  ; -2 is the graphics screen color
     (vector_image x1 y1 x2 y1 -1)            ; -1 is the cursor color
     (vector_image x2 y1 x2 y2 -1)
     (vector_image x2 y2 x1 y2 -1)
     (vector_image x1 y2 x1 y1 -1)
     (end_image)
   )
(princ)