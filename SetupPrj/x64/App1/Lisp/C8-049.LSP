;;-------------------------------------------------------------------------;;
;; Change tools - Layer / Color / LType change function.
;; 1994. 2. 15

;;-------------------------------------------------------------------------;;
;; Layer change.

;(defun c:CHANGE_LAYER ( / ss la dsp_list)
;	(cadpl)
 ;  (setvar "cmdecho" 0)
;   (print ">> Layer Change")
;   (lisp_init)
;   (setq ss T)
;   (while ss
;      (setq ss (ssget))
;      (if ss
;         (progn
;            (setq ename (entsel (msgtable 811;|"\n>> To what entity ? "|;)))
;            (if ename
;               (setq la (cdr (assoc 8 (entget (car ename)))))
;               (setq la (car (get_layer "LAYER" "0" "S")))
;            ) ; end if - ename
;            (if la
;               (progn
;                  (command "change" ss "" "p" "la" la "")
;                  (princ (strcat (msgtable 282;|"\n>> Change layer is "|;) la "."))
;               )
;            )
;         ) ; end progn
;      ) ; end if - ss
;   ) ; end while - ss
;   (lisp_reco)
;   (princ)
;) ; end c:lach ()

;;-------------------------------------------------------------------------;;
;; Color change.

(defun c:CHANGE_COLOR ( / ss ename la co costr)
   (cadpl)
   (setvar "cmdecho" 0)
   (print ">> Color Change")
   (lisp_init)
   (setq ss T)
   (while ss
   	(princ "\n색상을 변경할 객체 선택..")
      (setq ss (ssget))
      (if ss
         (progn
            (setq ename (entsel "\n기준 객체 선택: "))
            (if ename
               (progn
                  (setq co (cdr (assoc 62 (entget (car ename)))))
                  (if (not co)
                     (setq la (cdr (assoc 8 (entget (car ename))))
                           co (cdr (assoc 62 (tblsearch "layer" la))))
                  )
               )
               (setq co (acad_colordlg 1 t))
            ) ; end if - ename
            (if co
               (progn
                  (setq costr (col_numtostr co))
                  (if (= co 256) (setq co "bylayer" costr "bylayer"))
                  (if (= co 0)   (setq co "byblock" costr "byblock"))
                  (command "change" ss "" "p" "c"  co "")
                  (princ (strcat "\n" costr " 색상으로 변경."))
               )
            )
         ) ; end progn
      ) ; end if - ss
   ) ; end while - ss
   (lisp_reco)
   (princ)
) ; end c:coch ()

;;-------------------------------------------------------------------------;;
;; Ltype change

(defun c:CHANGE_LINETYPE ( / ss ename la lt lt_list lt_item dcl_id loop focus)
   (cadpl)
   (setvar "cmdecho" 0)
   (print ">> Linetype Change")
   (lisp_init)
   (setq ss T)
   (while ss
   	  (princ "\nLineType을 변경할 객체 선택..")
      (setq ss (ssget))
      (if ss
         (progn
            (setq ename (entsel "\n기준 객체 선택: "))
            (if ename
               (progn
                  (setq lt (cdr (assoc 6 (entget (car ename)))))
                  (if (not lt)
                     (setq la (cdr (assoc 8 (entget (car ename))))
                           lt (cdr (assoc 6 (tblsearch "layer" la))))
                  )
               )
               (setq lt (car (get_layer "LTYPE" "CEN" "S")))
            ) ; end if - ename
            (if lt
               (progn
                  (command "change" ss "" "p" "lt" lt "")
                  (princ (strcat "\n" lt " LineType으로 변경."))
               )
            )
         ) ; end progn
      ) ; end if - ss
   ) ; end while - ss
   (lisp_reco)
   (princ)
) ; end c:ltc ()

;;-------------------------------------------------------------------------;;
;; Elevation change.
(defun c:CHANGE_ELEV ( / loop s_obj inp)
  (cadpl)
  (print ">> Change Elevation")
  (lisp_init)
  (setvar "cmdecho" 0)
  (setq loop T)
  (while loop
    (princ "\nElevation을 변경할 객체 선택..")
    (setq S_obj (ssget))
    (if S_obj
      (progn
        (setq Inp (getdist "\nElevation: "))
        (if (numberp inp) (command "change" S_obj "" "p" "EL" inp ""))
      )
      (setq loop nil)
    )
  )
  (lisp_reco)
  (princ)
) ; end c:elch ()

;;-------------------------------------------------------------------------;;
;; Thickness change
(defun c:CHANGE_THICK ( / loop s_obj inp)
  (cadpl)
  (print ">> Change Thickness")
  (lisp_init)
   (setvar "cmdecho" 0)
  (setq loop T)
  (while loop
    (princ "\n두께를 변경할 객체 선택..")
    (setq S_obj (ssget))
    (if S_obj
      (progn
        (setq Inp (getdist "\n두께: "))
        (if (numberp inp) (command "change" S_obj "" "p" "TH" Inp ""))
      )
      (setq loop nil)
    )
  )
  (lisp_reco)
  (princ)
) ; end c:tkch ()

;;-------------------------------------------------------------------------;;
;; Point change.
(defun c:CHANGE_POINT ( / loop s_obj inp n ename elist)
  (cadpl)
  (print ">> Change Point")
  (lisp_init)
  (setvar "cmdecho" 0)
  (setq loop T)
  (while loop
    (setq s_obj (ssget))
    (if s_obj
      (progn
        (setq n 0 ename T)
        (while (setq ename (ssname s_obj n))
          (if ename
            (progn
              (setq elist (entget ename))
              (if (/= (cdr (assoc 0 elist)) "LINE")
                (setq s_obj (ssdel ename s_obj))
                (setq n (1+ n))
              )
            )
          )
        ) ; end while
        (if (and s_obj (> (sslength s_obj) 0))
          (progn
            (setq Inp (getpoint "\n변경점: "))
            (command "change" S_obj "" Inp)
          )
          (setq loop nil)
        ) ; end if - ss
      ) ; end progn - s_obj
      (setq loop nil)
    ) ; end if - s_obj
  )
  (lisp_reco)
  (princ)
) ; end c:ptch ()

;;-------------------------------------------------------------------------;;
;; Text change.
(defun c:CHANGE_TEXT ( / loop s_obj inp n ename elist)
  (cadpl)
  (print ">> Change Text")
  (lisp_init)
  (setvar "cmdecho" 0)
  (setq loop T)
  (while loop
    (princ "\n변경할 문자 선택..")
    (setq S_obj (ssget))
    (if S_obj
      (progn
        (setq n 0)
        (repeat (sslength s_obj)
          (setq ename (ssname s_obj n))
          (setq elist (entget ename))
          (if (= (cdr (assoc 0 elist)) "TEXT")
            (progn
              (command "select" ename)
              (setq ent (entsel "\n기준 객체 선택: "))
              (if ent
                 (setq inp (cdr (assoc 1 (entget (car ent)))))
                 (progn
                    (setq Inp (getstring (strcat "\n새 문자열 <"
                                   (cdr (assoc 1 elist)) "> : ")))
                    (if (= inp "") (setq inp (cdr (assoc 1 elist))))
                 )
              )
              (command "")
              (setq elist (subst (cons 1 inp) (assoc 1 elist) elist))
              (entmod elist)
            )
          )
          (setq n (1+ n))
        )
      )
      (setq loop nil)
    )
  ) ; end while
  (lisp_reco)
  (princ)
) ; end c:txch ()

;;-------------------------------------------------------------------------;;
;; Text height change.
(defun c:CHANGE_HEIGHT ( / loop s_obj ent inp n elist)
  (cadpl)
  (print ">> Change Text Height")
  (lisp_init)
  (setvar "cmdecho" 0)
  (setq loop T)
  (while loop
    (setq S_obj (ssget))
    (if S_obj
      (progn
        (setq n 0 ename T)
        (while (setq ename (ssname s_obj n))
          (if ename
            (progn
              (setq elist (entget ename))
              (if (/= (cdr (assoc 0 elist)) "TEXT")
                (setq s_obj (ssdel ename s_obj))
                (setq n (1+ n))
              )
            )
          )
        ) ; end while
        (if (> (sslength s_obj) 0)
          (progn
            (setq ent (entsel "\n기준 객체 선택: "))
            (if ent
               (setq inp (cdr (assoc 40 (entget (car ent)))))
               (progn
                  (setq Inp (getreal "\n높이 : "))
                  (if (not inp) (setq inp (cdr (assoc 40 elist))))
               )
            )
            (setq n 0)
            (repeat (sslength s_obj)
              (setq ename (ssname s_obj n))
              (setq elist (entget ename))
              (setq elist (subst (cons 40 inp) (assoc 40 elist) elist))
              (entmod elist)
              (redraw ename)
              (setq n (1+ n))
            )
          )
        )
      )
      (setq loop nil)
    )
  ) ; end while
  (lisp_reco)
  (princ)
) ; end c:thch ()

;;-------------------------------------------------------------------------;;
;; Text style change.
(defun c:CHANGE_STYLE ( / loop s_obj n elist)
  (cadpl)
  (print ">> Change Text Style")
  (lisp_init)
  (setq inp nil)
   (setvar "cmdecho" 0)
  (setq loop T)
  (while loop
    (setq S_obj (ssget))
    (if S_obj
      (progn
        (setq n 0 ename T)
        (while (setq ename (ssname s_obj n))
          (if ename
            (progn
              (setq elist (entget ename))
              (setq estyle (cdr (assoc 7 elist)))
              (if (/= (cdr (assoc 0 elist)) "TEXT")
                (setq s_obj (ssdel ename s_obj))
                (setq n (1+ n))
              )
            )
          )
        ) ; end while
        (if (> (sslength s_obj) 0)
          (progn
            (setq ent (entsel "\n기준 객체 선택: "))
            (if ent
               (setq inp (cdr (assoc 7 (entget (car ent)))))
               (setq inp (car (get_layer "STYLE" "" "S"))) ;STANDARD
            )
            (if inp
              (progn
                (setq n 0)
                (repeat (sslength s_obj)
                  (setq ename (ssname s_obj n))
                  (setq elist (entget ename))
                  (setq elist (subst (cons 7 inp) (assoc 7 elist) elist))
                  (entmod elist)
                  (redraw ename)
                  (setq n (1+ n))
                )
              )
            )
          ) ; end progn
        ) ; end if - s_obj
      )
      (progn
        (setq loop nil)
      )
    )
  ) ; end while
  (lisp_reco)
  (princ)
) ; end c:tsch ()
(princ)
