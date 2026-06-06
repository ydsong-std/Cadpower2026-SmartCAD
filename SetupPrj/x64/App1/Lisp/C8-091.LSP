;; Block change program - Simple / Detail / 3D
;;------------------------MAIN	FUNCTION-----------------------------------;;

(defun c:3D_BLOCK_CHANGE ( / b_select)
   (cadpl)
   (print ">> 3D Block Change")
   (lisp_init)
   (if (member "3d_cadp" (ai_table "LAYER" 4))
      (setvar "clayer" "3d_cadp")
      (command "layer" "m" "3d_cadp" "")
   )
   (setq b_select (ssget "x" (list (cons -4 "<AND")(cons 0 "INSERT")
		     (cons -4 "<OR") (cons 2 "2p-*") (cons 2 "1p-*")
		     (cons -4 "OR>") (cons -4 "AND>"))))
   (if (and b_select (> (sslength b_select) 0))
      (progn
	 (command "copy" b_select "" "0,0" "0,0")
	 (command "change" b_select "" "p" "la" "3d_cadp" "")
	 (ch_blk b_select "3" "chb2")
      )
   )
   (lisp_reco)
   (princ)
)

(defun c:DETAIL_TO_SIMPLE ( / b_select b_code flag)
   (cadpl)
   (print ">> Detail to Simple")
   (lisp_init)
   (setvar "cmdecho" 0)
   (setq b_select (ssget "x" (list (cons 0 "INSERT")
				   (cons 2 "2p-*"))))
   (if b_select
      (progn
	 (setq b_code "1" flag "chb2")
	 (ch_blk b_select b_code flag)	       ;;SELECTED BLOCK CHANGE
      )
   )
   (lisp_reco)
   (princ)
) ; end c:det_sim()

(defun c:SIMPLE_TO_DETAIL ( / b_select b_code flag)
   (cadpl)
   (print ">> Simple to Detail")
   (lisp_init)
   (setvar "cmdecho" 0)
   (setq b_select (ssget "x" (list (cons 0 "INSERT")
				   (cons 2 "1p-*"))))
   (if b_select
      (progn
	 (setq b_code "2" flag "chb2")
	 (ch_blk b_select b_code flag)	       ;;SELECTED BLOCK CHANGE
      )
   )
   (lisp_reco)
   (princ)
) ; end c:sim_det()

(defun c:LIBRARY_BLOCK_CHANGE ( / b_code b_select w_change c_hlight flag)
   (cadpl)
   (print ">> Library Block Change")
   (lisp_init)
   (setq c_hlight (getvar "highlight"))
   (setvar "highlight" 1)
   (setq b_select T)
   (while b_select
      (setq b_select (ssget (list (cons 0 "INSERT"))))
      (setq flag "chb")
      (if b_select
	 (progn
	    (initget "Simple Detail 3d  ")
	    (setq w_change (getkword "변경 (Simple/Detail/3d) ? : "))
	    (cond
	       ((= w_change "Simple") (setq b_code "1"))
	       ((= w_change "Detail") (setq b_code "2"))
	       ((= w_change "3d")     (setq b_code "3"))
	       ((not w_change)	      (setq b_select nil))
	    )
	    (if w_change
	       (ch_blk b_select b_code flag)	     ;;SELECTED BLOCK CHANGE
	    )
	 )
      )
   ) ; end while - b_select
   (lisp_reco)
   (setvar "highlight" c_hlight)
   (princ)
) ; end chb_main ()

;;----------------------SELECTED BLOCK CHANGE -----------------------------;;

(defun ch_blk ( b_select b_code flag / num b_list
		b_name name_len chg_name e_name sbt_name
		b_delete ins_pt direct comp str1 dir_str)
   (setq num 0 b_delete (ssadd))
   (setq e_name T)
   (while e_name
      (setq e_name (ssname b_select num))      ;;MAKE LIST
      (if e_name
	 (progn
	    (setq b_list (entget e_name))
	    (setq b_name (cdr (assoc 2 b_list)))
	    (setq str1 (substr b_name 1 1))
	    (if (and ;(/= b_name comp)
		     (or (= str1 "1") (= str1 "2") (= str1 "3"))
		     (/= b_code str1)
		)
	       (progn
		  (setq name_len (strlen b_name)
			chg_name (substr b_name 2 (1- name_len))
			sbt_name (strcat b_code chg_name)
			ins_pt (cdr (assoc 10 b_list))
		  )
		  (setq dir_str (strcase (substr sbt_name 4 1)))
		  (cond
		     ((= dir_str "C") (setq direct "core/"))
		     ((= dir_str "D") (setq direct "door/"))
		     ((= dir_str "E") (setq direct "etc/"))
		     ((= dir_str "F") (setq direct "furn/"))
		     ((= dir_str "O") (setq direct "furn/"))
		     ((= dir_str "K") (setq direct "kitc/"))
		     ((= dir_str "S") (setq direct "symb/"))
		     ((= dir_str "T") (setq direct "toil/"))
		     ((= dir_str "W") (setq direct "wind/"))
		  ) ; end cond
		  (setq f_name (strcat cadp_path "\\libr\\" direct sbt_name ".dwg")
			d_path (findfile f_name)
		  )
		  (if d_path
		     (command "insert" d_path  ins_pt "" "" ""
			      "erase" "l" "")
		     (setq b_delete (ssadd e_name b_delete))
		  )
		  (setq b_list
			(subst (cons 2 sbt_name) (assoc 2 b_list) b_list)
		  )
		  (entmod b_list)
		  (redraw (entlast))
	       ) ; end progn
	    ) ; end if
	    (setq num (1+ num))
	    (setq comp b_name)
	 ) ; end progn
      ) ; end if
   ) ; end while
   (if (= flag "chb")
      (if (/= (sslength b_delete) 0)
	 (progn
	    (princ "\nHighlighted entity does not change block!")
	    (princ "\n계속하려면 space bar를 치시오")
	    (command "select" b_delete pause)
	 )
      )
   )
) ; end ch_blk ()

;;-------------------------------------------------------------------------;;
(princ)