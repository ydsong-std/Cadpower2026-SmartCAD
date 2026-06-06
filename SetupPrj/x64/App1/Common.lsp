;------------------------------------------------------------------------------
; Common.lsp for CADPOWER R10
;	- by lado - 2002/03/05
; 

(defun c:Rel_Point () 
	(getpoint (getpoint "\nOriginal Point: ") "\nRelative coordinate < @x,y / @len<ang>: ")
)

(defun c:Pick_Mid (/ pt1 pt2)
  (setvar "orthomode" 0)
  (if (setq pt1 (getpoint "\nPick 1 point: "))
    (progn
      (if (setq pt2 (getpoint "\nPick 2 point: "))
	  (polar pt1 (angle pt1 pt2) (/ (distance pt1 pt2) 2)) (princ))
    )
    (princ)
  )
)

(defun vspointcircle (svspt sclx vsx_y y vspointcolor)
  ; Arc start angle, Loop Angle Cal
  (setq stang  0
	lpsang stang                ; Arc Loop Start angle
	lpeang stang                ; Arc Loop End angle
	edang (dtr 360))            ; Arc end Angle
  ; Arc · ‹©·¡  e? LOOP DRAW

  (while edang ; Arc_end_angleµÁ Loop_Arc_angle §¡Ša.
    (setq chop1 (polar svspt lpsang sclx)
	  chop2 (polar svspt lpeang sclx))
    (vector_image (ban_updown (/ (car  chop1) (/ vsx_y y)))
		  (ban_updown (/ (cadr chop1) (/ vsx_y y)))
		  (ban_updown (/ (car  chop2) (/ vsx_y y)))
		  (ban_updown (/ (cadr chop2) (/ vsx_y y)))
		  vspointcolor)
    (if (<= edang (setq Lpsang lpeang
			lpeang (+ lpeang (dtr 10)))
	) ; First Arc Point Cal
      (setq lpeang edang edang nil)
    )
  )
)
(defun vslin (vslidename msg Chokey df1 df2 redr / inp)
  (command "vslide" vslidename)
  (initget Chokey)
  (setq inp (getkword (strcat msg "<" Chokey "> : ")))
  (redraw)
  (setq inp inp)
)
(defun sld_image (sld_key sld_name / x y)
   (setq x (dimx_tile sld_key) y (dimy_tile sld_key))
   (start_image sld_key)
   (if (= sld_key "logo")
    (fill_image 0 0 x y 7)
    (fill_image 0 0 x y 0)
   )
   (slide_image 0 0 x y sld_name)
   (end_image)
)
(defun cadp_box (up_list1 up_list2)
  (start_list up_list1)
  (mapcar 'add_list up_list2)
  (end_list)
)
(defun hanKeystr (Tif msg / returncode buf buflen Loop)
  (setq Loop T)
  (repeat 80 (print (strcat (chr 8) " " (chr 8))))(print msg)
  (if (and (= (type getstrh) 'EXSUBR) (= (wcmatch (getvar "acadver") "13*") nil))
    (setq buf (getstring T))
    (progn
      (setq buf "" buflen 0 Inp (grread))
      (while loop
	(cond ((= (car Inp)  2)
	       (cond ((= (cadr Inp)  8)
		      (if (> (setq buflen (strlen buf)) 0)
			(progn
			  (print (strcat (chr 8) " " (chr 8)))
			  (setq buflen (1- buflen))
			  (setq buf (substr buf 1 buflen))
		     )) )
		     ((or (and (= Tif T) (= (cadr Inp) 32)) (and (= Tif T) (= (cadr Inp) 10)))
		      (setq loop nil returncode buf))
		     ((and (/= (type getstrh) nil) (= (strcase buf) "(H)"))
		      (terpri) (setq buf (getstrh) inp nil loop nil)
		     )
		     ((or (= (cadr Inp) 13) (= (cadr Inp) 10))
		      (setq loop nil returncode buf))
		     (T ; (and (>= (cadr Inp) 32) (<= (cadr Inp) 126))
		      (print (chr (cadr Inp)))
		      (setq buf (strcat buf (chr (cadr Inp))))
		     )
	       )
	      )
	)
	(if (/= Loop nil) (setq  Inp (grread)))
      )
    )
  )
  (setq returncode buf)
)
;;;=================3d tool
;; Get color
(defun get_3dcol (3dcol img_key txt_key / col_num col_str)
   (setq col_num (atoi(col_strtonum 3dcol)))
   (if (setq col_num (acad_colordlg col_num))
      (progn
	 (set_3dcol img_key col_num)
	 (set_tile txt_key (setq col_str (col_numtostr col_num)))
      )
      (setq col_str 3dcol)
   )
   col_str
)

;; Color a tile, and draw a border around it
(defun set_3dcol (tile color / x y)
   (setq x (dimx_tile tile))
   (setq y (dimy_tile tile))
   (start_image tile)
   (fill_image 0 0 x y color)
   (if (= color 7)
      (rect_3dcol 0 0 x y 0)
      (rect_3dcol 0 0 x y 7)
   )
   (end_image)
)

;; Draw a border around a color tile
(defun rect_3dcol (x1 y1 x2 y2 color)
   (setq x2 (- x2 1))
   (setq y2 (- y2 1))
   (vector_image x1 y1 x2 y1 color)
   (vector_image x2 y1 x2 y2 color)
   (vector_image x2 y2 x1 y2 color)
   (vector_image x1 y2 x1 y1 color)
)
(defun 3d_slay (lcol / ln)
   (setq ln (strcat "3d_" lcol))
   (if (member ln (ai_table "LAYER" 4))
      (setvar "clayer" ln)
      (command "layer" "m" ln "c" lcol "" "")
   )
   (command "color" lcol)
)
;;;========acad utils
;;; (ai_table <table name> <bit> )
;;;
;;; Returns a list of items in the specified table.  The bit values have the
;;; following meaning:
;;;  0  List all items in the specified table.
;;;  1  Do not list Layer 0 and Linetype CONTINUOUS.
;;;  2  Do not list anonymous blocks.
;;;         A check against the 70 flag for the following bit:
;;;                  1  anonymous block
;;;  4  Do not list externally dependant items.
;;;         A check against the 70 flag is made for any of the following
;;;         bits, which add up to 48:
;;;                 16  externally dependant
;;;                 32  resolved external or dependant
;;;  8  Do not list Xrefs.
;;;         A check against the 70 flag for the following bit:
;;;                  4  external reference
;;;  16 Add BYBLOCK and BYLAYER items to list.
;;;
(defun ai_table (table_name bit / tbldata table_list just_name)
  (setq tbldata nil)
  (setq table_list '())
  (setq table_name (strcase table_name))
  (while (setq tbldata (tblnext table_name (not tbldata)))
    (setq just_name (cdr (assoc 2 tbldata)))
    (cond
      ((= "" just_name))               ; Never return null Shape names.
      ((and (= 1 (logand bit 1))
	    (or (and (= table_name "LAYER") (= just_name "0"))
		(and (= table_name "LTYPE")
		     (= just_name "CONTINUOUS")
		)
	    )
      ))
      ((and (= 2 (logand bit 2))
	    (= table_name "BLOCK")
	    (= 1 (logand 1 (cdr (assoc 70 tbldata))))
      ))
      ((and (= 4 (logand bit 4))
	    ;; Check for Xref dependents only.
	    (zerop (logand 4 (cdr (assoc 70 tbldata))))
	    (not (zerop (logand 48 (cdr (assoc 70 tbldata)))))

      ))
      ((and (= 8 (logand bit 8))
	    (not (zerop (logand 4 (cdr (assoc 70 tbldata)))))
      ))
      ;; Vports tables can have similar names, only display one.
      ((member just_name table_list)
      )
      (T (setq table_list (cons just_name table_list)))
    )
  )
  (cond
    ((and (= 16 (logand bit 16))
	  (= table_name "LTYPE") ) (setq table_list (cons "BYBLOCK"
     (cons "BYLAYER" table_list))) )
    (t)
  )
  table_list
)
;;;
;;; (ai_strtrim <string> )
;;;
;;; Trims leading and trailing spaces from strings.
(defun ai_strtrim (s)
  (cond
    ((/= (type s) 'str) nil)
    (t (ai_strltrim (ai_strrtrim s)))
  )
)
(defun ai_strltrim (s)
  (cond
    ((eq s "") s)
    ((/= " " (substr s 1 1)) s)
    (t (ai_strltrim (substr s 2)))
  )
)
(defun ai_strrtrim (s)
  (cond
    ((eq s "") s)
    ((/= " " (substr s (strlen s) 1)) s)
    (t (ai_strrtrim (substr s 1 (1- (strlen s)))))
  )
)
(defun wh_focus (item2 the_list / item3 focus)
   (setq focus (- (length the_list)
		  (length (member item2 the_list)))
   )
   focus
) ; end focus ()
(defun bolt_in (inp1 pp1 pp2 pp3 / bo1 bo2)
  (setq bo1 (polar inp1 (+ a (dtr 0)) pp1))
  (setlayer "C32")
  (command "insert" (strcat cadp_path "\\libr\\symb\\bolt") bo1 "1" "" (rtd a))
  (if (> pp2 1)
    (progn
      (repeat (fix (- pp2 1))
	(setq bo2 (polar bo1 (+ a (dtr 0)) pp3))
	(command "copy" "l" "" bo1 bo2)
	(setq bo1 bo2)
      )
    )
  )
)
(defun filler_in (inp1  tt1 tt2 tt3 / b01 b02)
    (setq b01 (polar inp1 (+ a (dtr 0)) tt1))
    (setlayer "C32")
    (command "insert" (strcat cadp_path "\\libr\\symb\\filler") b01 tt2 "" (rtd a))
    (if (> tt3 1)
       (progn
	(repeat
		  (fix (- tt3 1))
	      (setq b02 (polar b01 (+ a (dtr 0)) tt1))
	       (command "copy" "l" "" b01 b02)
	       (setq b01 b02)
	     )
       )
    )
)
;;IGD ¿¡¼­ LDOT1 »ç¿ë
(DEFUN C:LDOT1()
 ;;(command "insert" "ejdot") "0,0" "" ^c)
 ; DIMENSION   V
 (SETVAR "DIMASZ" 1)
 (command "dim" "dimblk" "" "exit")
 (princ)
)

(DEFUN C:LDOT2()
 (command "insert" (strcat l#b "ghk") "0,0" "" ^c)
 ;a DIMENSION   V
 (SETVAR "DIMASZ" 2.5)
 (command "dim" "dimblk" "ghk" "exit")
)
(DEFUN C:LDOT3()
 (command "insert" (strcat l#b "ghk1") "0,0"  "" ^c)
 ; DIMENSION   V
 (SETVAR "DIMASZ" 2.5)
 (command "dim" "dimblk" "ghk1" "exit")
)
(DEFUN C:LDOT4()
 ; DIMENSION   V
 (SETVAR "DIMASZ" 2.5)
 (command "dim" "dimblk" "." "exit")
)
(DEFUN C:LDOT()
 (setvar "osmode" 32)
 (SETQ PP (GETPOINT "\n>> Insert  block  point [1.P] : "))
 (command "insert" "ejdot"  PP DS "" 0)
)
(DEFUN C:LDOT5()
 ;;(command "insert" "ghk2" "0,0"  "" ^c)
 ; DIMENSION   V
 (SETVAR "DIMASZ" 2.5)
 ;;(command "dim" "dimblk" "ghk2" "exit")
)

(defun c:start ()
 (setq start_key "RESTART")
 (c:ddstart)
)

(defun c:lbi ()
   (cadpl)
   (lisp_init)
   (if (= bname nil) (setq bname ""))
   (setq bname (getfiled "Select drawing file" bname "dwg" 8))
   (if (/= bname nil)
   (progn
     (initget "Y N")
     (setq ans (getkword "\n>> Block Explode [Y/N] ? <N> : "))
     (if (= ans nil) (setq ans "N"))
     (setvar "cmdecho" 1)
     (if (= ans "Y")
	 (command "insert" (strcat "*" bname) pause pause pause)
	 (command "insert" bname pause pause pause pause)
     )
     (setvar "cmdecho" 0)
   ))
   (lisp_reco)
   (princ)
) ; end bin ()
(defun @ffile (@wkf @ext / @wk)
  (if (null @wkf) (setq @wkf @wkbk))
  (if (null (setq @wk (findfile (strcat @wkf @ext))))
     (if (null (setq @wk (findfile (strcat "./" @wkf @ext))))
	(setq @wk (findfile (strcat @pathlsp @wkf @ext)))
     )
  )
  @wk
)
(defun C:fload (/ @wk @wkk)
  (setq @wkbk @wk)
  (if (setq @wk (@ffile (getstring "\n>> Append Load Function : ") ".lsp"))
     (load @wk)
     (print (strcat ">>>File \"" @fnwk ".lsp\" not found in the following path(s)\n"
		    (getenv "acad") "\"set ACAD=path1;path2;...\" not found"
	    )
     )
  )
)
(defun lisp_init ()
  ;/* System_Variable_Save  */
  (setq PI 3.14159265358979323846)
  (setq cu_osm (getvar "osmode")     ;/* Current Osnap      */
	cu_oco (getvar "cecolor")    ;/* Current Color      */
	cu_oli (getvar "celtype")    ;/* Current LineType   */
	cu_ola (getvar "clayer")     ;/* Current Layer      */
	cu_oor (getvar "orthomode")  ;/* Current orthomode  */
	cu_osa (getvar "snapang")    ;/* Current Snap Angle */
	cu_ohl (getvar "highlight")  ;/* Current highlight  */
	cu_osb (getvar "snapbase")   ;/* Current Snap Base  */
	cu_obi (getvar "blipmode")   ;/* Current blipmode   */
	cu_pic (getvar "pickbox")   ;/* Current pickbox   */
	cu_ape (getvar "aperture")   ;/* Current aperture   */
	cu_pwid (getvar "plinewid") ;/* Current Pline Width */

	cu_sunit (getvar "snapunit") 


	cu_dle (getvar "dimdle")
	cu_dli (getvar "dimdli")
	cu_exe (getvar "dimexe")
	cu_exo (getvar "dimexo")
	cu_post (getvar "dimpost")
	cu_scale (getvar "dimscale")
	cu_se1 (getvar "dimse1")
	cu_se2 (getvar "dimse2")
	cu_tad (getvar "dimtad")
	cu_tih (getvar "dimtih")
	cu_tix (getvar "dimtix")
	cu_tofl (getvar "dimtofl")
	cu_toh (getvar "dimtoh")
	cu_tol (getvar "dimtol")
	cu_tsz (getvar "dimtsz")
	cu_txt (getvar "dimtxt")
  )
  (setvar "cmdecho" 0)
  (setvar "blipmode" 0)
  (setvar "osmode" 0)
  (setvar "snapunit" '(1 1))

	 
	 (command "undo" "Group") (princ " \n")
 
  ; Internal error handler defined locally
  (defun curr_err (s) ;;; If an error (such as CTRL-C) occurs while this command is active...
   ; (if (/= s "Function cancelled") (if (= s "quit / exit abort") (princ) (print (strcat "\n>> Error: " s))))
    (setvar "osmode"    cu_osm)
    (setvar "cecolor"   cu_oco)
    (setvar "celtype"   cu_oli)
    (setvar "clayer"    cu_ola)
    (setvar "orthomode" cu_oor)
    (setvar "snapang"   cu_osa)
    (setvar "highlight" cu_ohl)
    (setvar "snapbase"  cu_osb)
    (setvar "blipmode"  cu_obi)
    (setvar "pickbox"   cu_pic)
    (setvar "aperture"  cu_ape)
    (setvar "plinewid"  cu_pwid)
    (setvar "snapunit" cu_sunit)

	(setvar "snapunit" cu_sunit)
	;(setvar "dimblk1" cu_dblk1)
	;(setvar "dimblk2" cu_dblk2)
	(setvar "dimdle" cu_dle)
	(setvar "dimdli" cu_dli)
	(setvar "dimexe" cu_exe)
	(setvar "dimexo" cu_exo)
	(setvar "dimpost" cu_post)
	(setvar "dimscale" cu_scale)
	(setvar "dimse1" cu_se1)
	(setvar "dimse2" cu_se2)
	(setvar "dimtad" cu_tad)
	(setvar "dimtih" cu_tih)
	(setvar "dimtix" cu_tix)
	(setvar "dimtofl" cu_tofl)
	(setvar "dimtoh" cu_toh)
	(setvar "dimtol" cu_tol)
	(setvar "dimtsz" cu_tsz)
	(setvar "dimtxt" cu_txt)


    (setq *error* ErrSav)
    (command "undo" "_en")
    (princ)
  )
  ; Set our new error handler
  (setq ErrSav *error* *error* curr_err)
  (princ)
)
(defun lisp_reco ()
  (setq *error* ErrSav)
  (setvar "osmode"    cu_osm)
  (setvar "cecolor"   cu_oco)
  (setvar "celtype"   cu_oli)
  (setvar "clayer"    cu_ola)
  (setvar "orthomode" cu_oor)
  (setvar "snapang"   cu_osa)
  (setvar "highlight" cu_ohl)
  (setvar "snapbase"  cu_osb)
  (setvar "blipmode"  cu_obi)
  (setvar "pickbox"   cu_pic)
  (setvar "aperture"  cu_ape)
  (setvar "plinewid"  cu_pwid)
  (setvar "snapunit" cu_sunit)

	(setvar "dimdle" cu_dle)
	(setvar "dimdli" cu_dli)
	(setvar "dimexe" cu_exe)
	(setvar "dimexo" cu_exo)
	(setvar "dimpost" cu_post)
	(setvar "dimscale" cu_scale)
	(setvar "dimse1" cu_se1)
	(setvar "dimse2" cu_se2)
	(setvar "dimtad" cu_tad)
	(setvar "dimtih" cu_tih)
	(setvar "dimtix" cu_tix)
	(setvar "dimtofl" cu_tofl)
	(setvar "dimtoh" cu_toh)
	(setvar "dimtol" cu_tol)
	(setvar "dimtsz" cu_tsz)
	(setvar "dimtxt" cu_txt)

 (command "undo" "_en")
  (princ)
)

(defun dtr (a) (* 3.14159265358979323846 (/ a 180.0)))

(defun rtd (a) (/ (* a 180.0) 3.14159265358979323846))

(princ)

