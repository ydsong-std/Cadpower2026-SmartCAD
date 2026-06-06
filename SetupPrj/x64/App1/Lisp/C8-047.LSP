(DEFUN C:ZOOM_1 (/ XY YO XM YM fYD CP)
  (cadpl)
  (setvar "CMDECHO" 0)
  (SETQ XY (CDR (GETVAR "VSMAX")))
  (SETQ YO (APPLY '+ XY))
  (SETQ XM (CDR (GETVAR "VSMIN")))
  (SETQ YM (APPLY '+ XM))
  (SETQ YD (/ (- YO YM) 2))
  (SETQ CP (GETPOINT "\nZoom의 중심점: "))
  (COMMAND "'ZOOM" "C" CP YD)
  (princ)
)
(DEFUN C:ZOOM_2 (/ XY YO XM YM YD CP)
  (cadpl)
  (setvar "CMDECHO" 0)
  (SETQ XY (CDR (GETVAR "VSMAX")))
  (SETQ YO (APPLY '+ XY))
  (SETQ XM (CDR (GETVAR "VSMIN")))
  (SETQ YM (APPLY '+ XM))
  (SETQ YD (/ (- YO YM) 4))
  (SETQ CP (GETPOINT "\nZoom의 중심점: "))
  (COMMAND "ZOOM" "C" CP YD)
  (princ)
)
(DEFUN C:ZOOM_3 (/ XY YO XM YM YD CP)
  (cadpl)
  (setvar "CMDECHO" 0)
  (SETQ XY (CDR (GETVAR "VSMAX")))
  (SETQ YO (APPLY '+ XY))
  (SETQ XM (CDR (GETVAR "VSMIN")))
  (SETQ YM (APPLY '+ XM))
  (SETQ YD (/ (- YO YM) 8))
  (SETQ CP (GETPOINT "\nZoom의 중심점: "))
  (COMMAND "ZOOM" "C" CP YD)
  (princ)
)
(DEFUN C:ZOOM_4 (/ XY YO XM YM YD CP)
  (cadpl)
  (setvar "CMDECHO" 0)
  (SETQ XY (CDR (GETVAR "VSMAX")))
  (SETQ YO (APPLY '+ XY))
  (SETQ XM (CDR (GETVAR "VSMIN")))
  (SETQ YM (APPLY '+ XM))
  (SETQ YD (/ (- YO YM) 16))
  (SETQ CP (GETPOINT "\nZoom의 중심점: "))
  (COMMAND "ZOOM" "C" CP YD)
  (princ)
)
(DEFUN C:ZOOM_5 (/ XY YO XM YM YD CP)
  (cadpl)
  (setvar "CMDECHO" 0)
  (SETQ XY (CDR (GETVAR "VSMAX")))
  (SETQ YO (APPLY '+ XY))
  (SETQ XM (CDR (GETVAR "VSMIN")))
  (SETQ YM (APPLY '+ XM))
  (SETQ YD (/ (- YO YM) 32))
  (SETQ CP (GETPOINT "\nZoom의 중심점: "))
  (COMMAND "ZOOM" "C" CP YD)
  (princ)
)
(DEFUN C:ZOOM_X()
 (cadpl)
 (setvar "CMDECHO" 0)
 (COMMAND "ZOOM" "W" (GETVAR "VSMIN") (GETVAR "VSMAX"))
  (princ)
)
(defun z:drawbox ()                        ; draw the box
   (grdraw ll ul -1)  (grdraw ul ur -1)
   (grdraw ur lr -1)  (grdraw lr ll -1)
   (if (= mode 0) (cenx) (z:arrow))
)
(defun cenx ()                           ; draw center X
   (grdraw x1 x2 -1)  (grdraw x3 x4 -1)
)
(defun z:arrow ()                          ; draw sizing arrow
   (grdraw a1 a4 -1)  (grdraw a2 a4 -1)  (grdraw a3 a4 -1)
)
(defun z:defbox ()                         ; redefine box parameters & draw
   (setq deltay (* deltax aspect))       ; assume deltax & center were
   (setq inp (grread T))              ; get input, tracking
   (setq xcen (car center) ycen (cadr center))  ; reset in higher level
   (setq lx (- xcen deltax) ux (+ xcen deltax)) ; lower/upper X/Y for box
   (setq ly (- ycen deltay) uy (+ ycen deltay))
   (setq ll (list lx ly) ul (list lx uy))  ; corners of box
   (setq ur (list ux uy) lr (list ux ly))
   (setq yp (+ ycen arm) ym1 (- ycen arm))  ; upper/lower Y for cross and arrow
   (setq a1 (list (- ux arm) yp) a2 (list (- ux arm) ym1)) ; left arrow tips
   (setq a3 (list (- ux arm arm) ycen))  ; arrow tail
   (setq a4 (list ux ycen))              ; right end of all three
   (setq x1 (list (- xcen arm) ym1) x2 (list (+ xcen arm) yp))  ; ends of X
   (setq x3 (list (- xcen arm) yp) x4 (list (+ xcen arm) ym1))
   (z:drawbox)
)

(defun c:ZOOM_BOX(/ arm aspect center deltax inp loop mode prev pt source)
   (cadpl)
   (lisp_init)
   (setq center (getvar "VIEWCTR"))      ; start at screen center
   (setvar "LASTPOINT" (setq prev center)) ; try to re-center cursor
   (setq aspect (/ (cadr (setq aspect (getvar "SCREENSIZE"))) (car aspect)))
   (setq deltax (* 0.3 (getvar "VIEWSIZE")))  ; use 1/4 screen box
   (setq arm (* 0.1 deltax) mode 0 loop T) ; initially in box move mode
   (z:defbox)
   (setq T 0)
   (while loop
      (setq inp (grread T))              ; get input, tracking
      (setq source (car inp) pt (cadr inp))  ; isolate source and # or point
      (cond ((= source 3)                ; "pick" button?
               (cenx) (z:arrow)            ; erase old & draw new or vice versa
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
                  (z:drawbox)              ; erase old box
                  (z:defbox)               ; set new center/size and draw
               )))
            ((or (and (= source 6) (= pt 0))     ; button 1, or
                 (and (= source 2)               ; keyboard and
                      (or (= pt 13) (= pt 32)))) ; CR or blank?
               (z:drawbox)                 ; erase old box
               (command "ZOOM" "W" ll ur)
               (setq loop nil))          ; exit
            (T                           ; any other grread value
               (z:drawbox)                 ; erase old box
               ;(setq loop nil) ; exit
               (z:defbox)
            )
      )
   )
   (lisp_reco)
  (princ)
)
(princ)
;realzoom.lsp
