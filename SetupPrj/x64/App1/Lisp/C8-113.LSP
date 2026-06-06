;;; remove temp lisp start ....
(if (not dtr) (defun dtr (a) (* 3.14159265358979323846 (/ a 180.0))))
(if (not rtd) (defun rtd (a) (/ (* a 180.0) 3.14159265358979323846)))
(if (not setlayer)
(defun setlayer (cmav1)
  (cond ((= cmav1 "C01") (command "color" 1)) ;|C01º—¯±¬å,Â‚¬å                      CEN 1 CEN|;
        ((= cmav1 "C02") (command "color" 2)) ;|C02‹¡–—,‹¡Á¡,¥¡,Àé‰©,Àé‹e—w         COL 2 CON|;
        ((= cmav1 "C03") (command "color" 2)) ;|C03Å¥ÇaŸ¡Ëa ¥bÁA(Š¹¡¢‰),ˆå¢‰¶A‰Â¬å COL 2 CON|;
        ((= cmav1 "C04") (command "color" 2)) ;|C04b¥b,¯¥.»wÂ‚ˆå¢‰,”e¡e¬å—w      COL 2 CON|;
        ((= cmav1 "C05") (command "color" 3)) ;|C05§¡b¥b,‰·ˆe¥b                  WAL 3 CON|;
        ((= cmav1 "C06") (command "color" 3)) ;|C06‰wœ¢Äe b·¡                       WAL 3 CON|;
        ((= cmav1 "C07") (command "color" 4)) ;|C07¢…,¤hÃ±                          WID 4 CON|;
        ((= cmav1 "C08") (command "color" 4)) ;|C08Àw¢…                             WID 4 CON|;
        ((= cmav1 "C09") (command "color" 4)) ;|C09¢…,Àw¢…Ëi(”e¡e¬å)                WID 4 CON|;
        ((= cmav1 "C10") (command "color" 4)) ;|C10ˆaŠ(¯©,¦´ú—w),ˆb¹·¯¡¬é¢‰     FUR 4 CON|;
        ((= cmav1 "C11") (command "color" 4)) ;|C11ÑÁ¸w¯©,ˆb¹·¬é§¡¯¡¬é¢‰            FUR 4 CON|;
        ((= cmav1 "C12") (command "color" 5)) ;|C12 aˆq¬å,—w‰¡¬å                    FIN 5 CON|;
        ((= cmav1 "C13") (command "color" 5)) ;|C13ÐÃ¡,”eµi¸—w                    HAT 5 CON|;
        ((= cmav1 "C14") (command "color" 5)) ;|C14Èa·©,¶A¦¸ža aˆq,¶A¦´‚¬á¬áŸ¡—w HAT 5 CON|;
        ((= cmav1 "C15") (command "color" 4)) ;|C15‰”e,µIŸ¡¥A·¡Èá                  COR 4 CON|;
        ((= cmav1 "C16") (command "color" 4)) ;|C16³aA‹¡ Ê·³Š,¤iÅ¡“¡,OPENÎa¯¡    COR 4 CON|;
        ((= cmav1 "C17") (command "color" 3)) ;|C17¢…¸a,®•¸a                        TEX 3 CON|;
        ((= cmav1 "C18") (command "color" 2)) ;|C18¯©¡w,Â‚µi¤åÑ¡—w                  TIT 2 CON|;
        ((= cmav1 "C19") (command "color" 2)) ;|C19•¡¡eÈa·¡Ëi—w                     TIT 2 CON|;
        ((= cmav1 "C20") (command "color" 7)) ;|C20ˆb¹· ˆåÂ‚¯±¥©,Š¹¡¯±¥©,‹¡Ñ¡—w    SYM 7 CON|;
        ((= cmav1 "C21") (command "color" 7)) ;|C21Ã¡®¬å                           DIM 7 CON|;
        ((= cmav1 "C22") (command "color" 7)) ;|C22Ã¡®¬å ®•¸a                      DIM 7 CON|;
        ((= cmav1 "C23") (command "color" 7)) ;|C23KEY PLAN,ºÀa¸w                  SIT 7 CON|;
        ((= cmav1 "C24") (command "color" 7)) ;|C24•¡¡,”»¡‰w‰¬å,Ða®ÀáŸ¡‰É·Îa¯¡ SIT 7 CON|;
        ((= cmav1 "C25") (command "color" 1)) ;|C25¹¡‰w¯¡¬é¢‰                       LAN 1 CON|;
        ((= cmav1 "C26") (command "color" 1)) ;|C26»¡¸â•¡,´e•¡,Š¸â•¡—w           SIT 1 CON|;
        ((= cmav1 "C27") (command "color" 7)) ;|C27¯©¡w¤b¯a—w                       SYM 7 CON|;
        ((= cmav1 "C28") (command "color" 6)) ;|C28‹¡Èa,¤ñ—w                      ETC 6 CON|;
        ((= cmav1 "C29") (command "color" 4)) ;|C29•¡¡e ´·¯¢                        FOR 4 CON|;
        ((= cmav1 "C30") (command "color" 7)) ;|C30** ¬a¶w¸a Å¡—a                     0 7 CON|;
        ((= cmav1 "C31") (command "color" 7)) ;|C31** ¬a¶w¸a Å¡—a                     0 7 CON|;
  )(princ)
)
)
;;;; remove temp lisp end  ....
(defun input_device (Tif Inp msg / returncode Inp buf buflen Loop)
  ; ¤åÑ¡ ¬åÈ‚ Ðq®
  ; TIF   =   nil ·¡¡e SPACE ¢…¸a ·³b ˆa“w
  ; TIF   =   T   ·¡¡e SPACE ¢…¸a ·³b·e ENTERµÁ •··©.
  ; INP   =   ¬å ·³b ¢…¸a.
  ; MSG   =   Command area ÏaŸ¥Ëa ¶w.
  (setq Loop T)
  (repeat 80 (princ (strcat (chr 8) " " (chr 8))))(princ msg)
  (setq start nil buf "" buflen 0)
  (while loop
    (cond ((= (car Inp)  2)
           ; Key Board  "ASCII CODE" bufut
           (cond ((= (cadr Inp)  8)
                  (if (> (setq buflen (strlen buf)) 1)
                    (progn
                      (princ (strcat (chr 8) " " (chr 8)))
                      (setq buflen (1- buflen))
                      (setq buf (substr buf 1 buflen))
                    )
                    (progn
                      (princ (strcat (chr 8) " " (chr 8)))
                      (setq buflen (1- buflen))
                      (setq buf (substr buf 1 buflen))
                  ) )
                 )
                 ((or (and (= Tif T) (= (cadr Inp) 32))
                      (and (= Tif T) (= (cadr Inp) 10)))
                  (setq loop nil returncode buf))
                 ((or (= (cadr Inp) 13)
                      (= (cadr Inp) 10))
                  (setq loop nil returncode buf))
                 ((and (>= (cadr Inp) 32) (<= (cadr Inp) 126))
                  (princ (chr (cadr Inp)))
                  (setq buf (strcat buf (chr (cadr Inp))))
    )     ))     )
    (if (/= Loop nil) (setq  Inp (grread)))
  )
  (setq returncode buf)
)

(defun Viewinput (loopif / inp msg)
  (setq Loop T   inpb nil)
  (repeat 80 (princ (strcat (chr 8) " " (chr 8))))

  (if (and (= vm_up 3) (= vm_dn 7))
    (setq msg (strcat "Requires numeric.  Max number "
                      (rtos (* (- hm_right hm_left)  (- (+ vm_dn 1) vm_up)))
                      " Number/Point : "))
    (setq msg (strcat "Requires numeric.  Max number "
                      (rtos (* (- hm_right hm_left 1)  (- (+ vm_dn 1) vm_up)))
                      " Number/Point : "))
  )
  (princ msg)
  (while Loop
    (if loopif
      (setq inp (grread 5))
      (setq inp (grread))
    )
    (setq kk inp)
    (setq ChoVpt (cadr inp))
    ;(princ "\n ") (princ(Viewpointcheck) ;)
    (setq loop T)
    (setq inp kk)
    (cond ((= (car inp) 3)
           (setq ChoVpt (cadr inp)
                 loop nil)
           (setq inp (Viewpointcheck))
          )
          ((= (car inp) 6)
            (if (= (cadr inp) 2)
              (progn
                (princ "\n ^C^CCancel")
                (stop)
              )
            )
          )
          ((= (car inp) 2)
           (setq inp  (input_device T inp msg))
           (if (/= (setq inp (atoi inp)) 0)
             (if (and (= vm_up 3) (= vm_dn 7))
               (if  (<= inp (* (- hm_right hm_left)  (- (+ vm_dn 1) vm_up))) (setq loop nil))
               (if  (<= inp (* (- hm_right hm_left 1)  (- (+ vm_dn 1) vm_up))) (setq loop nil))
             )
             (setq loop nil)
           )
          )
    )
  )
  (setq inp inp)
)

(defun Viewpointcheck (/ inp)
  (setq ChoHV  (car  ChoVpt))
  (setq ChoVV  (cadr ChoVpt))
  (setq li -1 Si 0 loop T
        Hlistlen (length HorVal))

  (while (and (>= Hlistlen (setq li (1+ li))) loop)
    (if (and (<= (nth Li      HorVAL) ChoHV)
             (>= (nth (1+ li) HorVAL) ChoHV))
      (progn
        (setq Si  (+ 1 li)  loop nil)
  ) ) )
  (setq lj -1 Sj 0
        loop T
        Vlistlen (length VerVal))
  (while (and (>= Vlistlen (setq lj (1+ lj))) loop)
    (if (and (>= (nth Lj      VerVAL) ChoVV)
             (<= (nth (1+ lj) VerVAL) ChoVV))
      (progn
        (setq Sj  (+ 1 lj)  loop nil)

  ) ) )
  (setq inp (list Si Sj))
)
(defun slideiconIN ( 1slidename vsdx vsdy hm_left hm_right vm_up vm_dn / si sj)
                   ;  1slidename = VSLIDE file NAME
                   ;  vsdx      = Horizontal Icon QUA
                   ;  vsdy      = Vertical Icon QUA
                   ;  hm_left   =
                   ;  hm_right  =
                   ;  vm_up     =
                   ;  vm_dn     =
  ;(setq olderr *error*
  ;      *error* vs1-er)
  (setq Vpt (getvar "VIEWCTR"))            ; ÑÁ¡e· º—´w Í¡·¥Ëa ´i´a‹¡.
  (setq MSX 558.0                          ; MSX¥e®µA 1024.0·i ”·³
        MSY 398.0)                         ; MSY¥e®µA  768.0·i ”·³
  (setq vsdxmod (rem vsdx 2)               ; vsdx(Horizontalˆ•®)· ¡¤·i ŠÐq. (Ñ©®·¥ˆa ¼b®·¡ˆa)
        vsdymod (rem vsdy 2)               ; vsdy(Verticalˆ•®)· ¡¤·i ŠÐq. (Ñ©®·¥ˆa ¼b®·¡ˆa)
        vsdxsec (fix (/ vsdx 2))           ; vsdx(Horizontalˆ•®) ¸é¤e ˆ•® ŠÐq.
        vsdysec (fix (/ vsdy 2)))          ; vsdy(Vertitalˆ•®) ¸é¤e ˆ•® ŠÐq.
  (setq CSX   (car  (getvar "screensize")) ; Current Screen Ð¬w•¡ Xˆt ŠÐa‹¡
        CSY   (cadr (getvar "screensize")) ; Current Screen Ð¬w•¡ Yˆt ŠÐa‹¡
        MXYP  (/ MSX MSY)                  ; ‹¡º… Ð¬w•¡ §¡·I ŠÐq.
        CXYP  (/ CSX CSY)                  ; Current Ð¬w•¡ §¡·I ŠÐq
        VIVER (getvar "VIEWSIZE")          ; Current Ð¬w•¡· Vertical Ça‹¡ ŠÐq.
        VIHOR (* VIVER CXYP)               ; Current Ð¬w•¡· Horizontal Ça‹aŸi ŠÐq.
        PCMP  (- MXYP CXYP))               ; ‹¡º…Ð¬w•¡§¡·I - CurrentÐ¬w•¡§¡·I => Àa·¡Ð¬w•¡§¡·I

  (if (minusp PCMP)                        ; Ð¬w•¡ §¡ŠaÌe”e
    (progn
      (setq CXVSM (* (* VIHOR PCMP) 0.705) ;
            vvmm  (abs (/ CXVSM 2.0))
            CYVSM 0.0
            VSpt  (list (- (car vpt) vvmm) (cadr vpt))
            VIHOR (- VIHOR vvmm)
    ) )
    (progn
      (setq CXVSM 0.0
            CYVSM (* (* VIVER PCMP) 0.705)
            vvmm  (/ CYVSM 2.0)
            VSpt  (list (car vpt) (- (cadr vpt) vvmm))
            VIVER (- VIVER vvmm)
    ) )
  )
  (setq  VSECLEN (/ VIVER vsdy)                ; VerticalÇa‹¡· IconÇa‹¡.
         HSECLEN (/ VIHOR vsdx))               ; HorizontalÇa‹¡· IconÇa‹¡.

  ;(if (and (= vm_up 3) (= vm_dn 7))
  ;  (progn
  ;    (setq  H1 (- (car VSpt) (* HSECLEN vsdxsec)) ;; Horizontal LIST ‹¡º…ˆt Á¡‹¡ÑÁ.
  ;           HorVAL '()                            ;; Horizontal LIST Á¡‹¡ÑÁ.
  ;           li 0)                                 ;; »wˆaÃ¡ Á¡‹¡ÑÁ.
  ;    (repeat (+ vsdx 1)                           ;; Horizontal Iconˆ•®+1 LOOP ¬åÈ‚.
  ;      (setq li (+ li 1))                         ;; »wˆaÃ¡++;;
  ;      (if (and (> li hm_left) (> li hm_right))   ;;;;;;;;;;;;;
  ;        (setq HorVAL (append HorVAL (list H1))))
  ;      (setq H1 (+ H1 HSECLEN))                   ;; Horizontal LIST ‹¡º…ˆt »wˆa
  ;    )
  ;    (setq V1 (- (cadr VSpt) (* VSECLEN vsdysec)) ;; Vertical LIST ‹¡º…ˆt Á¡‹¡ÑÁ.
  ;          VerVAL '()                             ;; Vertical LIST Á¡‹¡ÑÁ.
  ;          li 0)                                  ;; »wˆaÃ¡ Á¡‹¡ÑÁ.
  ;    (repeat (+ vsdy 1)                           ;; Vertical Iconˆ•®+1 LOOP ¬åÈ‚.
  ;      (setq li (1+ li))                          ;; »w ˆa Ã¡
  ;      (if (and (>= li vm_up) (<= li vm_dn))
  ;        (setq VerVAL (append (list V1) VerVAL))  ;; Vertical LIST APPEND.
  ;      )
  ;      (setq V1 (+ V1 VSECLEN))                   ;; Vertical LIST ‹¡º…ˆt »wˆa
  ;    )
  ;  )
  ;  (progn
      (setq hm_left 1
            hm_right (+ vsdx 1)
            vm_up 1
            vm_dn (+ vsdy 1))
      (if (= vsdxmod 1)
        (progn
          (setq H1 (- (car VSpt) (+ (* HSECLEN vsdxsec) (/ HSECLEN 2))))
          (setq HorVAL '())
          (repeat (+ vsdx 1)
            (setq HorVAL (append HorVAL (list H1)))
            (setq H1 (+ H1 HSECLEN))
        ) )
        (progn
          (setq H1 (- (car VSpt) (* HSECLEN vsdxsec)))
          (setq HorVAL '())
          (repeat (+ vsdx 1)
            (setq HorVAL (append HorVAL (list H1)))
            (setq H1 (+ H1 HSECLEN))
      ) ) )

      (if (= vsdymod 1)
        (progn
          (setq V1 (- (cadr VSpt)
                      (+ (* VSECLEN vsdysec)
                         (/ VSECLEN 2)
                      )
                   )
          )
          (setq VerVAL '())
          ;(princ vsdy)
          (repeat (+ vsdy 1)
            (setq VerVAL (append (list V1) VerVAL))
            (setq V1 (+ V1 VSECLEN))
        ) )
        (progn
          (setq V1 (- (cadr VSpt) (* VSECLEN vsdysec)))
          (setq VerVAL '())
          (repeat  (+ vsdy 1)
            (setq VerVAL (append (list V1) VerVAL))
            (setq V1 (+ V1 VSECLEN))
      ) ) )
  ;  )
  ;)
  (command "VSLIDE" 1SlideNAME)                 ;; GRAPHICS AREA ÑÁ¡e ¥e‰w.
  ;(princ "\n CHekcCHekcCHekcCHekcCHekcCHekcCHekc \n")

  (setq inloop T)                              ;; LOOP ¥e® Á¡‹¡ÑÁ
  (while inloop                                ;; LOOP¥e® => inloop=T ·©˜.
    (setq inp (Viewinput nil))                ;; SUB FUNCTION CALL => Viewinput
    ;(setq inp (Viewinput T))                   ;;  (Viewinput T)   =>
                                               ;;  (Viewinput nil) =>
    (if (= (type inp) 'LIST)                   ;; "INP" ¥e®ˆa LIST·¥ˆa ˆñ»w
      (progn                                   ;; ·¡·A: KeyBoard·³b, Pointing_device·³b §¡Ša.
        (setq si (car inp)                     ;;
              sj (cadr inp)                    ;;
              returncode (+ si (* (- sj 1) (- hm_right hm_left)))
              inloop nil
        )
      )
      (setq inloop nil returncode inp)
    )
    ;;;(princ (strcat "\n" (rtos returncode 2 0) "\n"))
    ;;;(princ (strcat "\n" (rtos si 2 0) "  " (rtos sj 2 0) "    " (rtos (+ si (* (- sj 1) (- hm_right hm_left))) 2 0)))
    (if (AND (/= si 0) (/= sj 0))
      (setq inloop nil)
    )
  )
  ;;;(princ slidename ) (princ "  ") (princ vsdx )   (princ "  ")
  ;;;(princ vsdy )      (princ "  ") (princ hm_left) (princ "  ")
  ;;;(princ hm_right )  (princ "  ") (princ vm_up )  (princ "  ") (princ vm_dn)
  ;;;(setq *error* olderr)
  returncode
)

(defun vs1-er (s)
  (if (/= s "end process")
    (princ (strcat "\nError: " s))
  )
  (command "'redraw")
  (setq *error* olderr)
  (princ)
)

(defun scbf_txtmid (sca_1   ; Base point
                    sca_2   ; X Margin
                    sca_3   ; Y Magin
                    )
  (list (+ (car  sca_1) (abs (/ sca_2 2.0)))
        (+ (cadr sca_1) (abs (/ sca_3 2.0)))
) )
(defun scbFnew (/ scbFns)
  ; File name if = nil
  (if (= scbFn nil)
    (progn
      ;  temp File name save..
      (setq scbFns (getfiled " SLIDE MENU NEW File "
                             (strcat cadp_path "\\" "scr")
                             "psc"
                             1
      )            )
      (if scbFns
        (progn
          (setq scbFn scbFns scbIP nil)
          (if (not (new_dialog "scr_proto" dcl_id)) (exit))
          (action_tile "sce_spfun" "(setq scbv_fun $value)")
          (action_tile "sce_spsld" "(setq scbv_sld $value)")
          (action_tile "sce_sprow" "(setq scerow (atoi $value))")
          (action_tile "sce_spcol" "(setq scecol (atoi $value))")
          (action_tile "ok"        "(dong_dialog 1)")

          (setq run_if (start_dialog))
          ;(scb_mode_enable)

          (if (= run_if 1)
            (progn
              (setq scb_lst nil)
              (setq scerowl 0 scecoll 0 scb_lst nil)
              (repeat scerow
                (setq scerowl (1+ scerowl) scecoll 0)

                (repeat scecol
                  (setq scecoll   (1+ scecoll))
                  (setq scerowlsr (substr (strcat (rtos scerowl 2 0) " ") 1 2)
                        scerowlsc (substr (strcat (rtos scecoll 2 0) " ") 1 2))
                  (setq scb_lst (append scb_lst (list (strcat scerowlsr
                                                              ","
                                                              scerowlsc
                                                              ",                         ,    ")
                  )             )               )
              ) )
              (scb_lst_ncre)
              (scb_mode_enable)

            )
          )
          ; list creat
      ) )
    )
    (progn
      ; input roturn check value.
      (if (= scbIP T)
        (progn
          (if (not (new_dialog "scr_newmod" dcl_id)) (exit))
          (action_tile "scr_save"    "(done_dialog 1)")
          (action_tile "scr_discard" "(done_dialog 2)")
          (action_tile "scr_cancel"  "(done_dialog 3)")
          (setq run_if (start_dialog))
        )
        (setq run_if 0)
      )
      ; save + value delete.
      (if (/= run_if 3)
        (progn ; start progn
          ; File save roturn
          (if (= run_if 1)
            (progn
              (scb_Fls)         ; save sub function call.
              (setq scbIP nil)  ; input value nil setting
            )
          )

          ; Value reinit .
          ;;;;;;;;(princ "\n reinit ")
          ; modify ....          ; modify ....

          ; File name input.
          (setq scbFns
                (getfiled " SLIDE MENU NEW File "
                          ; default File name
                          scbFn
                          "psc" 1
          )     )
          (if scbFns
            (progn
              (setq scbFn scbFns scbIP nil)
              (if (not (new_dialog "scr_proto" dcl_id)) (exit))
              (action_tile "sce_spfun" "(setq scbv_fun $value)")
              (action_tile "sce_spsld" "(setq scbv_sld $value)")
              (action_tile "sce_sprow" "(setq scerow (atoi $value))")
              (action_tile "sce_spcol" "(setq scecol (atoi $value))")
              (action_tile "ok"        "(dong_dialog 1)")

              (setq run_if (start_dialog))
              (if (= run_if 1)
                (progn
                  (setq scerowl 0 scecoll 0)
                  (setq scb_lst nil)
                  (repeat scerow
                    (setq scerowl (1+ scerowl) scecoll 0)
                    
                    (repeat scecol
                      (setq scecoll (1+ scecoll))
                      (setq scerowlsr (substr (strcat (rtos scerowl 2 0) " ") 1 2)
                            scerowlsc (substr (strcat (rtos scecoll 2 0) " ") 1 2))
                      (setq scb_lst (append scb_lst (list (strcat scerowlsr
                                                                  ","
                                                                  scerowlsc
                                                                  ",                         ,    ")
                      )             )               )
                    )
                  )
                  (scb_lst_ncre)
                  (scb_mode_enable)

                  ; list creat
                )
              )
            )
          ); end if
        ); end progn
      ); end if
    ); end progn
  )
  (setq scbfn (ai_strtrim scbfn))
  (if (not scbfn)
    (princ)
    (cond ((= 0 (strlen scbfn))  (set_tile "sce_file_name" ""))
          ((> 29 (strlen scbfn)) (set_tile "sce_file_name" scbfn))
          ((> 29 (strlen scbfn)) (set_tile "sce_file_name" scbfn))
          (T                     (set_tile "sce_file_name" scbfn))
  ) )
  (princ)
)
; sssssssss
(defun scb_lst_ncre ()
  (if scbv_sld (set_tile "sce_sld_name" (strcase (ai_strtrim scbv_sld))))
  (if scbv_fun (set_tile "sce_fun_name" (strcase (ai_strtrim scbv_fun))))

  (setq scb_lsc 0)
  (if scb_lst
    (progn
      (scb_updbox "scl_list1" scb_lst scb_lsc)
      (scb_lst_set (car scb_lst))
  ) )
  (princ)
)

(defun scbFopen ()
  ; File name if = nil
  (if (= scbFn nil)
    (progn
      ;  temp File name save..
      (setq scbFns
            (getfiled " SLIDE MENU OPEN File "
                      (strcat cadp_path "\\" "scr")
                      "psc" 0
      )     )
      ; File name input ok.
      (if (and scbFns (findfile scbFns))
        (progn
          ; File open load dialog new init........
          ; modify ...............................
          (setq scbFn scbFns)
          (if (and scbFns (findfile scbFns))
            (progn
              ; File open load dialog new init....
              ; modify ...........................
              (setq scbFn scbFns scbIP nil scb_lsc 0)
              ; File open ->
              ; read list, first record set.......
              (scb_Flc)
              ; list box setting.. function call..
              (scb_updbox "scl_list1" scb_lst scb_lsc)
              ; list box current setting..........
              (set_tile "scl_list1" "0")
              ; dialog box enable ................
              (scb_mode_enable)
              (scb_lst_set (nth 0 scb_lst))
            )
          ); end if
        )
      )
    )
    (progn
      ; input roturn check value.
      (if (= scbIP T)
        (progn
          (if (not (new_dialog "scr_newmod" dcl_id)) (exit))
          (action_tile "scr_save"    "(done_dialog 1)")
          (action_tile "scr_discard" "(done_dialog 2)")
          (action_tile "scr_cancel"  "(done_dialog 3)")
          (setq run_if (start_dialog))
        )
        (setq run_if 0)
      )
      ; save + value delete.
      (if (/= run_if 3)
        (progn ; start progn
          ; File save roturn
          (if (= run_if 1)
            (progn
              (scb_Fls)         ; save sub function call.
              (setq scbIP nil)  ; input value nil setting
            )
            (progn
              (setq scbIP nil)
            )
          )
          ; Value reinit .
          ;;;;;;;;(princ "\n reinit ")
          ; modify ....          ; modify ....
          ; File name input.
          (setq scbFns
                (getfiled " SLIDE MENU OPEN File "
                          ; default File name
                          scbFn
                          "psc" 2
          )     )
          (if (and scbFns (findfile scbFns))
            (progn
              ; File open load dialog new init....
              ; modify .....
              (setq scbFn scbFns scbIP nil scb_lsc 0)
              ; File open -> read list, first record set.
              (scb_Flc)
              ; list box setting.. function call..
              (scb_updbox "scl_list1" scb_lst scb_lsc)
              ; list box current setting..........
              (set_tile "scl_list1" "0")
              ; dialog box enable ................
              (scb_mode_enable)
              (scb_lst_set (nth 0 scb_lst))
            )
          ); end if
        ); end progn
      ); end if
    ); end progn
  )
  (if scbfn (set_tile "sce_file_name" scbfn))
  (princ)
)
(defun scb_updbox (listkey1 listval1 listloc1)
  (start_list listkey1)
  (mapcar 'add_list listval1)
  (end_list)
  (if listloc1 (set_tile listkey1 (itoa listloc1)))
)
(defun scb_Flc () ; scr File open list creat....
  (setq scb_lst '())
  (if (and (/= (findfile scbFn) nil)
           (setq scbFrp (open scbFn "r"))
      )
    (progn
      ; Set scbFrp <- File record point <- File description
      (while (setq scbFlr (read-line scbFrp))
        ; list attach
        (setq scbFlrt scbFlr)

        ;(terpri)(princ scbFlrt)
        (cond ((= (strcase (substr scbFlrt 1 8)) "FUNCTION")
               (setq scbv_fun (ai_strtrim (substr scbFlrt 16)))
               ;(princ "\n Check 1")
              )
              ((= (strcase (substr scbFlrt 1 5)) "SLIDE")
               (setq scbv_sld (ai_strtrim (substr scbFlrt 13)))
               ;(princ "\n Check 2")
              )
              ((/= (ai_strtrim scbFlrt) "")
               (setq scb_lst (append scb_lst (list scbFlrt)))
               ;(princ "\n Check 3")
         )
        )
        ;;(setq scb_lst (append scb_lst (list scbFlr)))
      )
      (close scbFrp) (setq scbFrp nil) ; File point crear..

      ;(princ "\n Check")
        
  ) )
  ;;;;(princ "\n File close ")
  (princ)
)

(defun scb_Fls (/ scbFns)
  (setq scbFns
        (getfiled " Screem icon SAVE "
                  scbFn
                  "psc"  1
  )     )
  (if scbFns
    (progn
      ; (setq scbFn scbFns scbIP nil)
      (if ;(and (/= (findfile scbFn) nil)
               (setq scbFrp (open scbFns "w"))
          ;)
        (progn
          ;;;;(princ "\n File save Ok!.")
          (write-line (strcat "Function name: " scbv_fun) scbFrp)
          (write-line (strcat "Slide name: " scbv_sld) scbFrp)

          (if scb_lst
            (progn
              (foreach n scb_lst (write-line n scbFrp))
            )
          )
          (close scbFrp) (setq scbFrp nil n nil) ; File point crear..
          (setq scbIP nil)
          (set_tile "sce_file_name" scbfn)
        )
      )
    )
  )
)

(defun scb_FlsAs ()
  (setq scbFns
        (getfiled " SLIDE MENU Save_As "
                  scbFn
                  "psc"  1
  )     )
  (if scbFns
    (progn
      (setq scbFn scbFns scbIP nil)
      (if ;(and (/= (findfile scbFn) nil)
               (setq scbFrp (open scbFn "w"))
          ;)
        (progn
          (write-line (strcat "Function name: " scbv_fun) scbFrp)
          (write-line (strcat "Slide name: " scbv_sld) scbFrp)
          (if scb_lst
            (progn
              (foreach n scb_lst (write-line n scbFrp))
            )
          )
          (close scbFrp) (setq scbFrp nil n nil) ; File point crear..
          (set_tile "sce_file_name" scbfn)
          (setq scbIP nil)
        )
      )
    )
  )
)

(defun scsf_slst (sca_1)
  ;(princ "\n value=") (princ sca_1)
  ;(princ "    type=") (princ (type sca_1))
  (setq scb_lsc (atoi sca_1))
  (scb_lst_set (nth scb_lsc scb_lst))
  (princ)
)

(defun scsf_start ()
  (action_tile "scb_file_new"       "(scbFnew)(scb_lst_ncre)")
  (action_tile "scb_file_open"      "(scbFopen)(scb_lst_ncre)")
  (action_tile "scb_file_save"      "(scb_Fls)(setq scbIP nil)")
  (action_tile "scb_file_saveas"    "(scb_FlsAs)")
  (action_tile "scl_list1"          "(scsf_slst $value)")
  (action_tile "scb_append"         "(setq scbIP T) (scb_applst)")
  (action_tile "scb_insert"         "(setq scbIP T) (scb_inslst)")
  (action_tile "scb_delete"         "(setq scbIP T) (scb_dellst)")
  (action_tile "scb_draw"           "(done_dialog 3)")
  (action_tile "scb_make"           "(done_dialog 4)")
  (action_tile "sce_numrow"         "(scb_edit $key   1  2 0 $reason $value)")
  (action_tile "sce_numcol"         "(scb_edit $key   4  2 0 $reason $value)")
  (action_tile "sce_desc"           "(scb_edit $key   7 25 0 $reason $value)")
  (action_tile "sce_comm"           "(scb_edit $key  33 25 0 $reason $value)")
  ; dialog tile disable
  (if (/= scvRun_if 3) (scb_mode_disable))
  (princ)
)

(defun scb_mode_disable ()
  (mode_tile "scl_list1"  1)
  (mode_tile "scg_garder" 1)
  (mode_tile "scb_append" 1)
  (mode_tile "scb_insert" 1)
  (mode_tile "scb_delete" 1)
  (mode_tile "scb_file_save" 1)
  (mode_tile "scb_file_saveas" 1)
  (mode_tile "scb_draw"    1)
  (mode_tile "scb_make"    1)
  (princ)
)

(defun scb_mode_Enable ()
  (mode_tile "scl_list1"  0)
  (mode_tile "scg_garder" 0)
  (mode_tile "scb_append" 0)
  (mode_tile "scb_insert" 0)
  (mode_tile "scb_delete" 0)
  (mode_tile "scb_file_save" 0)
  (mode_tile "scb_file_saveas" 0)
  (mode_tile "scb_draw"    0)
  (mode_tile "scb_make"    0)
  (princ)
)

(defun scb_lst_set (scbclst / ttt1)

  (set_tile "sce_numrow"  (ai_strtrim (substr scbclst  1  2)))
  (set_tile "sce_numcol"  (ai_strtrim (substr scbclst  4  2)))
  (set_tile "sce_desc"    (ai_strtrim (substr scbclst  7 25)))
  (set_tile "sce_comm"    (ai_strtrim (substr scbclst 33)))
  (princ)
)

(defun scb_inslst (/ scb_lstc)
  (setq scbIP T)
  (setq scb_lstc nil
        pn       0)
  (if (/= scb_lsc 0)
    (repeat scb_lsc
      (setq scb_lstc (append scb_lstc (list (nth pn scb_lst))))
      (setq pn (1+ pn))
    )
  )
  (setq scb_lstc (append scb_lstc scb_lsto))
  (repeat (- (length scb_lst) pn)
    (setq scb_lstc (append scb_lstc (list (nth pn scb_lst))))
    (setq pn (1+ pn))
  )
  (setq scb_lst scb_lstc)
  (scb_updbox "scl_list1" scb_lst scb_lsc)
  (princ)
)

(defun scb_dellst (/ scb_lstc)
  (setq scbIP T)
  (setq scb_lstc nil
        pn       0)
  (repeat (length scb_lst)
    (if (/= pn scb_lsc)
      (progn
        (setq scb_lstc (append scb_lstc (list (nth pn scb_lst))))
      )
    )
    (setq pn (1+ pn))
  )
  (if (= (length scb_lstc) 0)
    (setq scb_lstc (append scb_lstc scb_lsto))
  )
  (if (= (- (length scb_lst) 1) scb_lsc)
    (setq scb_lsc (- (length scb_lstc) 1))
  )
  (setq scb_lst scb_lstc)
  (scb_updbox "scl_list1" scb_lst scb_lsc)
  (set_tile "scl_list1" (itoa scb_lsc))
  (princ)
)

(defun scb_applst ()
  ; Append new list
  (setq scbIP T)
  (setq scb_lst (append scb_lst scb_lsto)
        scb_lsc (- (length scb_lst) 1)
  )
  ; update dialog box ....
  (scb_updbox "scl_list1" scb_lst scb_lsc)
  ; reset dialog .........
  (scb_lst_set (nth scb_lsc scb_lst))
  (princ)
)

(defun scb_edit (sca_0 sca_1 sca_2 sca_3 sca_4 sca_5
                 / scb_lstc scb_lstb scb_lstb0 scb_lstb1 scb_lstb2 scb_lstb3 )
  (if (/= (ai_strtrim (substr (nth scb_lsc scb_lst) sca_1 sca_2))
          (ai_strtrim sca_5)
      )
    (progn
      ;;;; Auto Size locate.....
      ;;;; (princ "size togle=")(princ scb_autopage)
      (setq scbIP T)
      (setq scb_lstc nil
            pn       0)
      (if (/= scb_lsc 0)
        (repeat scb_lsc
          (setq scb_lstc (append scb_lstc (list (nth pn scb_lst))))
          (setq pn (1+ pn))
        )
      )
      (setq scb_lstb0 (nth pn scb_lst))
      (setq scb_lstb1 (substr scb_lstb0 1 (- sca_1 1)))
      (setq scb_lstb2 sca_5)

      ; space insert roturn...
      (repeat (- sca_2 (strlen sca_5))
        (if (= sca_3 0)
          (setq scb_lstb2 (strcat scb_lstb2 " "))
          (setq scb_lstb2 (strcat " " scb_lstb2))
      ) )
      (setq scb_lstb3 (substr scb_lstb0 (+ sca_1 sca_2)))
      (setq scb_lstb  (strcat scb_lstb1 scb_lstb2 scb_lstb3))
      (setq scb_lstc  (append scb_lstc (list scb_lstb)))
      (setq pn (1+ pn))
      (repeat (- (length scb_lst) pn)
        (setq scb_lstc (append scb_lstc (list (nth pn scb_lst))))
        (setq pn (1+ pn))
      )
      (setq scb_lst scb_lstc)
      (scb_updbox "scl_list1" scb_lst scb_lsc)
    )
  )

  (if (= sca_4 1)
    (progn
      (scb_actnext sca_0)
  ) )
  (princ)
)

(defun scb_actnext (sca_1 / sct_1)
  ;(princ "\n value=")(princ sca_1)
  ;(princ "=  type=")(princ (type sca_1))
  (setq sct_1 (member sca_1 scb_alst))
  (cond ((= sct_1 nil) (princ))
        ((= (length sct_1) 1)
         (mode_tile (car  scb_alst) 2)
        )
        (t
         (mode_tile (cadr sct_1) 2)
        )
  )
  (princ)
)

(defun C:SLID_MENU_MAKE ()
  (if (not cadp_path) (setq cadp_path "l:/cadp8"))
  ;(setq scb_lst '())
  (if (not ai_strtrim) (load "ai_utils"))
  ;;;;(lisp_init)
  (setq *error* nil)
  ;(setq scbIP nil)
  (if (= scbFn nil) (setq scb_lst '() scb_lst nil))


  (setq scb_lsto (list "  ,  ,                         ,                                      "))
;                      "12,12,123456789 123456789 12345
;                      "12,12,123456789 123456789 123456123456789 123456789 123456"))
;                      "12,12,123456789 123456789 123456123456789 123456789 123456"))
  (setq scb_olst (list "sce_numrow" "sce_numcol" "sce_desc"  "sce_comm"))

  (setvar "cmdecho" 0)                  ; load dialog
  (setq dcl_id (load_dialog "scr.dcl")) ; new  dialog
  (setq scvrun_if T)
  (while scvrun_if
    (if (not (new_dialog "scr_main" dcl_id)) (exit))
    ; scr load start action, default set_tile
    ;(setq scbFn scbFns scbIP nil)
    ;(scb_mode_Enable)
    ; list creat
    (setvar "blipmode" 0)
    (scsf_start)
    (if (= scvRun_if 3)
      (progn
         ; list box setting.. function call..
         (scb_updbox "scl_list1" scb_lst scb_lsc)
         ; list box current setting..........
         (set_tile "scl_list1" "0")
         ; dialog box enable ................
         (scb_mode_enable)
         (scb_lst_set (nth 0 scb_lst))
    ) )
    (if scb_lst
      (progn
        (scb_mode_Enable)
        (scb_lst_ncre)
        (set_tile "sce_file_name" scbfn)
        ; File point
    ) )
    (setq scvRun_if (start_dialog))
    (unload_dialog dcl_id)
    (cond ((= scvRun_if 3) (setq scvrun_if nil)(scdf_draw))
          ((= scvRun_if 4)
           (setq scvrun_if nil)
           (scdf_make)
          )
          (t
            (setq scvrun_if nil)
          )
  ) )
  ;(lisp_reco)
  (princ)
)

(defun scdf_fixmaxc (/ max_x max_y wfn rd_rec)
  (setq wfn 0)
  (while (and scb_lst (setq rd_rec (nth wfn scb_lst)))
    (setq max_y  (atoi (substr rd_rec  1 2))
          max_x  (atoi (substr rd_rec  4 2)))
    (if (<= scmx max_x) (setq scmx max_x))
    (if (<= scmy max_y) (setq scmy max_y))
    (setq wfn (+ wfn 1))
) )

(defun scdf_draw ()
  (if (setq scdf_ent (ssget  "l"))
    (progn
      (initget 1 "Yes No")
      (setq inp (getkword "\n \n Current drawing ALL ERASE <Y/N> :"))
      (if (= inp "Yes") (command "erase" "all" ""))
  ) )
  (setq dcl_id (load_dialog "scr.dcl"))
  (if (not (new_dialog "scr_drawtype" dcl_id)) (exit))
  (if (not sctd_num)    (setq sctd_num "1"))
  (if (not sctd_dis)    (setq sctd_dis "1"))
  (if (not sctd_cmd)    (setq sctd_cmd "0"))
  (if (not sctd_drtype) (setq sctd_drtype 2))

  (action_tile "sctd_number"       "(setq sctd_num $value)")
  (action_tile "sctd_disctxt"      "(setq sctd_dis $value)")
  (action_tile "sctd_cmdtxt"       "(setq sctd_cmd $value)")
  (action_tile "scid_2dbox"        "(setq sctd_drtype 1)(sctd_actdraw)")
  (action_tile "scid_3dbox"        "(setq sctd_drtype 2)(sctd_actdraw)")
  (action_tile "ok"        "(dong_dialog 1)")
  (if (= sctd_drtype 1)
    (progn
      (sld_image_bc "scid_2dbox" "cadp6(pk_scr1)")
      (sld_image_br "scid_3dbox" "cadp6(pk_scr2)")
      (mode_tile   "scid_2dbox" 4)
    )
    (progn
      (sld_image_br "scid_2dbox" "cadp6(pk_scr1)")
      (sld_image_bc "scid_3dbox" "cadp6(pk_scr2)")
      (mode_tile    "scid_3dbox" 4)
  ) )

  (set_tile "sctd_number"   sctd_num)
  (set_tile "sctd_disctxt"  sctd_dis)
  (set_tile "sctd_cmdtxt"   sctd_cmd)
  (setq sclv_run_if (start_dialog))
  ;(princ "\n sctd_num:")(princ sctd_num)(princ "\n sctd_dis:")(princ sctd_dis)
  ;(princ "\n sctd_drtype:")(princ sctd_drtype)
  
  (cond ((= sctd_drtype 1)
         (setq scmx 0 scmy 0)(scdf_fixmaxc) ;(princ "\n scmx")(princ scmx)(princ "   scmy") (princ scmy)
         (setq sclx   (/ 558.0 scmx)
               scly   (/ 398.0 scmy)
               sclyt  (/ scly 4.0)
               sclyth (/ sclyt 2.3))
         (command "layer" "m" "TXTHID" "c" "6" "" "")
         (command "layer" "m" "TXTLIN" "c" "4" "" "")

         (command "limits" '(-20 -20) '(578 418))
         (command "zoom"   '(-20 -20) '(578 418))
         ;(setlayer "C29")
         (command "line" '(0 398) '(0 0) "")
         (setq s1 (entlast))
         (command "line" '(0 0) '(558 0) "")
         (setq s2 (entlast))
         ;(setlayer "C21")
         (if (= sctd_dis "1")
           (progn
             (command "line" (list 0 (/ (/ 398.0  scmy) 4))
                             (list 558.0 (/ (/ 398.0  scmy) 4)) "")
             (setq s3 (entlast))
         ) )

         (command "color" "bylayer")
         ;(setq s1 (if s1 (entnext s1) (entnext)))
         ;(setq s2 (entnext s1))(setq s3 (entnext s2));(setq s4 (entnext s3))

         (command "array" s1 "" "R" "1" (rtos (1+ scmx) 2 0) (/ 558.0  scmx))
         (command "array" s2 "" "R" (rtos (1+ scmy) 2 0) "1" (/ 398.0  scmy))
         (if (= sctd_dis "1") (command "array" s3 "" "R" (rtos     scmy  2 0) "1" (/ 398.0  scmy)))
         (setq wfn 0)
         (while (setq rd_rec (nth wfn scb_lst))
           (setq sc_y  (atoi (substr rd_rec  1 2))
                 sc_x  (atoi (substr rd_rec  4 2)))
           ;(princ "\n  scmx=")(princ sc_x)(princ "    sclx=")(princ sclx)
           ;(princ "    scmy=")(princ sc_y)(princ "    scly=")(princ scly)
           ;(princ "    sclyt=")(princ sclyt)
           (setq scbv_txt1 (scbf_txtmid (list (+ 0.0 (* (1- sc_x) sclx))
                                              (- 398.0 (*  sc_y scly)))
                                        sclx  sclyt))
           (setq scbv_txt2 (scbf_txtmid (list (+ 0.0 (* sclyth 1.0)
                                                 (* (1- sc_x) sclx)
                                              )
                                              (- 398.0
                                                 (* sclyth 3.0)
                                                 (* (1- sc_y) scly)
                                        )     )
                                        (/ sclx 20) sclyt
           )               )
           (setq scbv_txt3 (scbf_txtmid (list (+ 0.0 ;(* sclyt 0.3)
                                                 (* (1- sc_x) sclx)
                                              )
                                              (- 398.0 (*  sc_y scly)))
                                        sclx (* scly 1.2)
           )               )
           (if (/= (ai_strtrim (substr rd_rec  7 25)) "")
             (if (= sctd_dis "1") (command "text" "m" scbv_txt1 (rtos sclyth 2 0) "0" (ai_strtrim (substr rd_rec  7 25))))
           )
           (command "layer" "s" "TXTHID" "")
           (if (= sctd_num "1") (command "text" scbv_txt2 (rtos (* sclyth 0.7) 2 0) "0" (ai_strtrim (rtos (+ (* scmx (1- sc_y)) sc_x)  2 0))))
           (command "layer" "s" "TXTLIN" "")
           ;(getpoint "\n scbv_txt3 " scbv_txt3 )
           (if (/= (ai_strtrim (substr rd_rec  33)) "")
             (progn
               (if (= sctd_cmd "1")
                 (command "text" "m" scbv_txt3 (rtos sclyth 2 0) "0" (ai_strtrim (substr rd_rec 33)))
               )
             )
           )
           ;(getpoint  "\n scbv_txt1 "scbv_txt1 )
           ;(getpoint  "\n scbv_txt2 "scbv_txt2 )
           ;(getpoint)(stop)
           (setq wfn (+ wfn 1))
        ))
        ((= sctd_drtype 2)
         (setq scmx 0 scmy 0)(scdf_fixmaxc) ;(princ "\n scmx")(princ scmx)(princ "   scmy") (princ scmy)
         (setq sclx   (/ 558.0 scmx)
               scly   (/ 398.0 scmy)
               sclyt  (/ scly 4.0)
               sclyth (/ sclyt 2.3))
         (command "layer" "m" "TXTHID" "c" "6" "" "")
         (command "layer" "m" "TXTLIN" "c" "4" "" "")

         (command "limits" '(-20 -20) '(578 418))
         (command "zoom"   '(-20 -20) '(578 418))
         ;(setlayer "C29")
         (command "pline" '(0 398) "w" "3" "3" '(0 0) '(558 0) '(558 398) "c")
         (setq s1 (entlast) s2 s1)

         (while (setq s2 (entnext s2))
           (setq s1 s2)
           ;(princ "\n Test Entity name:")(princ s1)
         )

         ;(setlayer "C21")
         (command "color" "bylayer")
         (command "line" (list (/ (/ 558.0  scmx) 12) (/ (/ 398.0  scmy) 12))
                         (list (/ (/ 558.0  scmx) 12)
                               (- (/ 398.0  scmy) (/ (/ 398.0  scmy) 12)))
                         (list (- (/ 558.0  scmx) (/ (/ 558.0  scmx) 12))
                                (- (/ 398.0  scmy) (/ (/ 398.0  scmy) 12)))
                         "")
         (command "color" 8)
         (command "pline" (list (/ (/ 558.0 scmx) 12) (/ (/ 398.0  scmy) 11))
                          "w" "1" "1"
                          (list (- (/ 558.0 scmx) (/ (/ 558.0  scmx) 12))
                                (/ (/ 398.0 scmy) 11))
                          (list (- (/ 558.0 scmx) (/ (/ 558.0  scmx) 12))
                                (- (/ 398.0 scmy) (/ (/ 398.0  scmy) 12)))
                          "")
         (command "color" "bylayer")
         (setq s1 (entnext s1))
         (setq sad (ssadd s1))

         (while (setq s1 (entnext s1))
           ;;;; (princ "\n Test Entity name:")(princ s1)
           (setq sad (ssadd s1 sad))
         )

         ;(getpoint "\n check point")

         (command "array" sad "" "R"
                  (rtos scmy 2 0)
                  (rtos scmx 2 0)
                  (/ 398.0  scmy)
                  (/ 558.0  scmx)
         )
         (setq wfn 0)
         (while (setq rd_rec (nth wfn scb_lst))
           (setq sc_y  (atoi (substr rd_rec  1 2))
                 sc_x  (atoi (substr rd_rec  4 2)))
           ;(princ "\n  scmx=")(princ sc_x)(princ "    sclx=")(princ sclx)
           ;(princ "    scmy=")(princ sc_y)(princ "    scly=")(princ scly)
           ;(princ "    sclyt=")(princ sclyt)
           (setq scbv_txt1 (scbf_txtmid (list (+ 0.0 (* (1- sc_x) sclx))
                                              (- 398.0 (*  sc_y scly)
                                                 (- (* sclyt 0.3))
                                        )     )
                                        sclx  sclyt))

           (setq scbv_txt2 (scbf_txtmid (list (+ 0.0 (* sclyth 2.0)
                                                 (* (1- sc_x) sclx)
                                              )
                                              (- 398.0
                                                 (* sclyth 3.5)
                                                 (* (1- sc_y) scly)
                                        )     )
                                        (/ sclx 20) sclyt
           )               )
           (setq scbv_txt3 (scbf_txtmid (list (+ 0.0 ;(* sclyt 0.3)
                                                 (* (1- sc_x) sclx)
                                              )
                                              (- 398.0 (*  sc_y scly)))
                                        sclx (* scly 1.2)
           )               )
           (if (/= (ai_strtrim (substr rd_rec  7 25)) "")
             (progn
               (command "layer" "s" "TXTLIN" "")
               (if (= sctd_dis "1") (command "text" "m" scbv_txt1 (rtos sclyth 2 0) "0" (ai_strtrim (substr rd_rec  7 25))))
           ) )
           (if (= sctd_num "1")
             (progn
               (command "layer" "s" "TXTHID" "")
               (command "text" "m" scbv_txt2 (rtos (* sclyth 0.7) 2 0) "0" (ai_strtrim (rtos (+ (* scmx (1- sc_y)) sc_x)  2 0)))
           ) )
           (if (/= (ai_strtrim (substr rd_rec  33)) "")
             (progn
               (if (= sctd_cmd "1")
                 (progn
                   (command "layer" "s" "TXTLIN" "")
                   (command "text"  "m" scbv_txt3 (rtos sclyth 2 0) "0" (ai_strtrim (substr rd_rec 33)))
                 )
           ) ) )
           (setq wfn (+ wfn 1)); loop count
        ))
        (T (princ))
  )
  (unload_dialog dcl_id)

  (princ)
)

(defun scbv_instr (s c / i l)
  (setq i 1 l (strlen s))
  (while (and (<= i l) (/= (substr s i 1) c)) (setq i (1+ i)))
  (if (> i l) nil i)
)

(defun scdf_make ()
  (if (not cadp_path) (setq cadp_path "."))

  (command "mslide" scbv_sld)
  (setq cccc (scb_fncvt scbFn))

  (setq sclv_slsp (strcat "\n(defun C:"
                          scbv_fun
                          " ()\n"
                          "  (setq rscbFn \""
                          cccc
                          "\")\n  (scbf_cmdrun) (princ)\n)"
  ))
  (setq aa sclv_slsp)

  (setq 2scbFrp (open (strcat cadp_path "\\" "pw_scr.lsp") "a"))
  (if (= 2scbFrp nil)
    (setq 2scbFrp (open (strcat cadp_path "\\" "pw_scr.lsp") "w"))
  )

  (if (= 2scbFrp nil)
    (progn
      (princ "\n File Point ERROR")
      (princ "\n File Point ERROR")
      (princ "\n File Point ERROR")
      (princ "\n File Point ERROR")
    )
    (progn
      ;(write-line sclv_slsp 2scbFrp)
      (princ sclv_slsp 2scbFrp)
      (close 2scbFrp) (setq scbFrp nil) ; File point crear..
  ) )
  (load (strcat cadp_path "\\" "pw_scr.lsp"))
  (princ)
)

(defun scbf_cmdrun ()
  (setq rscbFn (findfile rscbFn))
  (setq rscbFrp (open rscbFn "r"))
  ; Set rscbFrp <- File record point <- File description
  (if (= rscbFrp nil)
    (progn
      (princ "\n File point ERROR")
      (princ "\n File point ERROR")
      (princ "\n File point ERROR")
      (princ "\n File point ERROR")
      (princ "\n File point ERROR")
    )
    (progn
      (setq scb_lst nil)
      (while (setq rscbFlr (read-line rscbFrp))
        ; list attach
        (setq rscbFlrt rscbFlr)
        ;(terpri)(princ rscbFlrt)
        (cond ((= (strcase (substr rscbFlrt 1 8)) "FUNCTION")
               (setq rscbv_fun (ai_strtrim (substr rscbFlrt 16)))
               (setq aaa       (ai_strtrim (substr rscbFlrt 16)))
               ;(princ "\n Check 1")
              )
              ((= (strcase (substr rscbFlrt 1 5)) "SLIDE")
               (setq rscbv_sld (ai_strtrim (substr rscbFlrt 13)))
               (setq bbb       (ai_strtrim (substr rscbFlrt 13)))
               ;(princ "\n Check 2")
              )
              ((/= (ai_strtrim rscbFlrt) "")
               (setq scb_lst (append scb_lst (list rscbFlrt)))
               ;(princ "\n Check 3")(princ " rscbFlrt=") (princ rscbFlrt)
              )
        )
        ;;(setq scb_lst (append scb_lst (list rscbFlr)))
      )
   ) )
  (close rscbFrp) (setq rscbFrp nil) ; File point crear..
  (scdf_fixmaxc)
  ;(princ "\n \n CHeck..................................")
  ;(princ "\n rscbv_sld:")
  ;(princ rscbv_sld)
  ;(princ "\n ")
  (setq inp (slideiconIN rscbv_sld scmx scmy nil nil nil nil))
  (redraw)

  (setq aa  (nth (1- inp) scb_lst))
  (if (and (/= inp 0)
           aa
           (/= (ai_strtrim (substr aa 33)) "")
      )
    (progn
      ;;(princ "\n \n CHeck.................................")
      (setq bb  (ai_strtrim (substr aa 33)))
      (setq bb  (scb_strlcmd bb))
      (setq bbi 0)(terpri)
      (repeat (length bb)
        (princ " ") (setq cc (nth bbi bb))
        (cond ((= (strcase (substr cc 1 1)) "(")
               (terpri) (princ cc) (terpri)
               (eval (read cc))
              )
              ((= (strcase (substr cc 1 2)) "C:")
               (terpri) (princ cc) (terpri)
               (eval (list (read cc)))
              )
              ((= (strcase (substr cc 1 6)) "STRING")
               (setq ee (substr cc 8))
               (if (= ee "")
                 (setq dd (getpoint "\nPick point:"))
                 (setq dd (getpoint (strcat "\n " ee ": ")))
               )
               (command dd)
              )
              ((= (strcase (substr cc 1 7)) "*insert")
               (setq ee (strcat cadp_path (substr cc 9)))
               (command "INSERT")
               (command ee)
              )
              ((= (strcase (substr cc 1 5)) "POINT")
               (setq ee (substr cc 7))
               (if (= ee "")
                 (setq dd (getpoint "\nPick point:"))
                 (setq dd (getpoint (strcat "\n " ee "Point : "))))
               (command dd)
              )
              ((= (strcase (substr cc 1 13)) "SELECT_OBJECT")
               (setq ee (substr cc 15))
               (if (= ee "")
                 (princ "\nSelect object:")
                 (princ (strcat "\n " ee ": "))
               )
               (setq dd (ssget))
               (command dd)
               (command "")
              )
              ((= (strcase (substr cc 1 9)) "ENTER_KEY")
               (command "")
              )
              ((= (strcase (substr cc 1 6)) "ENTITY")
               (setq ee (substr cc 8))
               (if (= ee "")
                 (setq dd (entsel "\nSelect object:"))
                 (setq dd (entsel (strcat "\n " ee ": ")))
               )
               (command dd)
               (command "")
              )
              (t
               (princ cc)(command cc)
              )
        )
        (setq bbi (1+ bbi))
  ) ) )
  (princ)
)

(defun scb_strlcmd (scba_1)
;(defun ccc (scba_1)
  (setq scbl_slen  (strlen scba_1))
  (setq scbl_saddl nil
        scbl_sadds ""
        scbl_saddt ""
        scbl_sadda 0
        scbl_li 0)
  (repeat scbl_slen
    (setq scbl_li (1+ scbl_li))
    (setq scbl_saddt (substr scba_1 scbl_li 1))
    (cond ((= scbl_saddt "(")
           (setq scbl_sadda (1+ scbl_sadda))
           (setq scbl_sadds (strcat scbl_sadds scbl_saddt))
          )
          ((and (>= scbl_sadda 0) (= scbl_saddt ")"))
           (setq scbl_sadda (1- scbl_sadda))
           (setq scbl_sadds (strcat scbl_sadds scbl_saddt))
           (if (= scbl_sadda 0)
             (progn
               (setq scbl_saddl (append scbl_saddl (list scbl_sadds)))
               (setq scbl_sadds "")
           ) )
          )
          ((and (<= scbl_sadda 0) (= scbl_saddt " "))
           (setq scbl_saddl (append scbl_saddl (list scbl_sadds)))
           (setq scbl_sadds ""
                 scbl_sadda 0
          ))
          (t
           (setq scbl_sadds (strcat scbl_sadds scbl_saddt))
          )
    )
  )
  ;;;(princ "\n Check point value: scbl_saddl:") (princ scbl_saddl) (princ ":")

  (setq scbl_saddl (append scbl_saddl (list scbl_sadds)))
  scbl_saddl
)

(defun scb_fncvt (scba_1)
  (setq scbl_sadds    ""
        scbl_saddt    ""
        scbl_li       (+ (strlen scba_1) 1)
        scb_fncvt_loop t
  )
  (while (and scb_fncvt_loop
              (< 0 scbl_li)
         )
    (setq scbl_li (1- scbl_li))
    (setq scbl_saddt (substr scba_1 scbl_li 1))
    (if (or (= scbl_saddt "\\")
            (= scbl_saddt "/")
        )
      (setq scb_fncvt_loop nil)
      (setq scbl_sadds (strcat scbl_saddt scbl_sadds))
    )
  )
  ;;;(Princ "\n scbl_sadds:")(princ scbl_sadds)(princ "=")
  (setq scbl_saddl (append scbl_saddl (list scbl_sadds)))
  scbl_sadds
)

(defun sctd_actdraw ()
  (if (= sctd_drtype 1)
    (progn
      (sld_image_bc "scid_2dbox" "cadp6(pk_scr1)")
      (sld_image_br "scid_3dbox" "cadp6(pk_scr2)")
      (mode_tile   "scid_2dbox" 4)
    )
    (progn
      (sld_image_br "scid_2dbox" "cadp6(pk_scr1)")
      (sld_image_bc "scid_3dbox" "cadp6(pk_scr2)")
      (mode_tile    "scid_3dbox" 4)
  ) )
  (princ)
)

(defun scdf_slide_make ()
  (if (not (new_dialog "scr_drawtype" dcl_id)) (exit))
  (if (not sctd_num) (setq sctd_num "1"))
  (if (not sctd_dis) (setq sctd_dis "1"))
  (if (not sctd_cmd) (setq sctd_dis "0"))
  (if (not sctd_drtype) (setq sctd_drtype 2))

  (action_tile "sctd_number"       "(setq sctd_num $value)")
  (action_tile "sctd_disctxt"      "(setq sctd_dis $value)")
  (action_tile "sctd_cmdtxt"       "(setq sctd_cmd $value)")
  (action_tile "scid_2dbox"        "(setq sctd_drtype 1)(sctd_actdraw)")
  (action_tile "scid_3dbox"        "(setq sctd_drtype 2)(sctd_actdraw)")

  (action_tile "ok"        "(dong_dialog 1)")
  (if (= sctd_drtype 1)
    (progn
      (sld_image_bc "scid_2dbox" "cadp6(pk_scr1)")
      (sld_image_br "scid_3dbox" "cadp6(pk_scr2)")
      (mode_tile   "scid_2dbox" 4)
    )
    (progn
      (sld_image_br "scid_2dbox" "cadp6(pk_scr1)")
      (sld_image_bc "scid_3dbox" "cadp6(pk_scr2)")
      (mode_tile    "scid_3dbox" 4)
  ) )

  (set_tile "sctd_number"   sctd_num)
  (set_tile "sctd_disctxt"  sctd_dis)
  (set_tile "sctd_cmdtxt"   sctd_cmd)
  (setq run_if (start_dialog))
  ;;;;;;;(princ "\n sctd_num:")    (princ sctd_num)
  ;;;;;;;(princ "\n sctd_dis:")    (princ sctd_dis)
  ;;;;;;;(princ "\n sctd_cmd:")    (princ sctd_cmd)
  ;;;;;;;(princ "\n sctd_drtype:") (princ sctd_drtype)
  (if (= run_if 1)
    (progn
      (princ)
    )
  )
  (princ)
)

(defun sld_image_br (sld_key sld_name / x y)
  (setq x (dimx_tile sld_key) y (dimy_tile sld_key))
  (start_image sld_key)
  (if (= sld_key "logo")
    (fill_image 0 0 x y 7)
    (fill_image 0 0 x y 0))
  (slide_image 5 5 (- (fix (* x 1.3)) 10) (- y 10) sld_name)
  (end_image)
)

(defun sld_image_bc (sld_key sld_name / x y)
  (setq x (dimx_tile sld_key) y (dimy_tile sld_key))
  (start_image sld_key)
  (if (= sld_key "logo")
    (fill_image 0 0 x y 7)
    (fill_image 0 0 x y 0))
  (slide_image 5 5 (- (fix (* x 1.3)) 10) (- y 10) sld_name)
  ;(setq x1 (+ 0 1)) (setq y1 (+ 0 1))
  ;(setq x2 (- x 2)) (setq y2 (- y 2))
  (vector_image (+ 0 1) (+ 0 1) (- x 2) (+ 0 1) 1)(vector_image (- x 2) (+ 0 1) (- x 2) (- y 2) 1)
  (vector_image (- x 2) (- y 2) (+ 0 1) (- y 2) 1)(vector_image (+ 0 1) (- y 2) (+ 0 1) (+ 0 1) 1)
  (vector_image (+ 0 2) (+ 0 2) (- x 3) (+ 0 2) 1)(vector_image (- x 3) (+ 0 2) (- x 3) (- y 3) 1)
  (vector_image (- x 3) (- y 3) (+ 0 2) (- y 3) 1)(vector_image (+ 0 2) (- y 3) (+ 0 2) (+ 0 2) 1)
  (vector_image (+ 0 3) (+ 0 3) (- x 4) (+ 0 3) 1)(vector_image (- x 4) (+ 0 3) (- x 4) (- y 4) 1)
  (vector_image (- x 4) (- y 4) (+ 0 3) (- y 4) 1)(vector_image (+ 0 3) (- y 4) (+ 0 3) (+ 0 3) 1)
  (end_image)
)

