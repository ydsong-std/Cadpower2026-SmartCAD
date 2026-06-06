;; 3dface edge invisible.
;; 1994. 3. 29.

(defun c:3d_miv ( / vdir umode)
   (cadpl)
   (print ">> 3d Face Edge Invisible.")
   (lisp_init)
   (setvar "cmdecho" 0)
   (graphscr)
   (setq vdir (getvar "viewdir"))
   (setq umode (getvar "worlducs"))
   (if (or (= umode 0) (not (equal vdir (list 0.0 0.0 1.0))))
      (princ "\n>> View is not plan to UCS. Command result may not be obvious.")
   )
   (miv_main)
   (lisp_reco)
   (princ)
) ; end c:minv ()
(defun miv_main ( / f1 f2 fpt_list i j fpt1 fpt2 temp ss n plus elist
                    p1 p2 p3 p4 p_list m l ip flag)
   (setq f1 T)
   (while f1
      (setq f1 (getpoint "\n시작점: "))
      (if f1
         (progn
            (setq f2 f1 fpt_list (list f1))
            (while f2
               (setq f2 (getpoint f1 "\n다음점: "))
               (if f2
                  (progn
                     (grdraw f1 f2 7 1)
                     (setq fpt_list (cons f2 fpt_list))
                     (setq f1 f2)
                  )
               )
            )
         )
      )
      (if (and fpt_list (> (length fpt_list) 1))
         (progn
            (setq i -1 j 0)
            (repeat (1- (length fpt_list))
               (setq fpt1 (nth (setq i (1+ i)) fpt_list))
               (setq fpt2 (nth (setq j (1+ j)) fpt_list))
               (setq temp (list fpt1 fpt2))
               (setq ss (ssget "f" temp))
               (if ss
                  (progn
                     (setq n 0 plus 0)
                     (repeat (sslength ss)
                        (setq elist (entget (ssname ss n)))
                        (if (= (cdr (assoc 0 elist)) "3DFACE")
                           (progn
                              (setq p1 (wh_item 10 elist))
                              (setq p2 (wh_item 11 elist))
                              (setq p3 (wh_item 12 elist))
                              (setq p4 (wh_item 13 elist))
                              (setq p_list (list p1 p2 p3 p4))
                              (setq m -1 l 0)
                              (repeat (length p_list)
                                 (setq m (1+ m) l (1+ l))
                                 (if (= l (length p_list)) (setq l 0))
                                 (setq ip (inters (nth m p_list)
                                                  (nth l p_list) fpt1 fpt2))
                                 (if ip
                                    (progn
                                       (cond ((= l 1) (setq flag 1))
                                             ((= l 2) (setq flag 2))
                                             ((= l 3) (setq flag 4))
                                             ((= l 0) (setq flag 8))
                                       )
                                       (setq plus (+ flag plus))
                                    )
                                 )
                              ) ;  end repeat - p_list
                              (setq flag (+ (wh_item 70 elist) plus))
                              (setq elist (subst (cons 70 flag)
                                          (assoc 70 elist) elist))
                              (entmod elist)
                           )
                        ) ; end if - 3dface
                        (setq n (1+ n) plus 0 p_list nil)
                     ) ; end repeat - ss
                  ) ; end progn
                  (setq comp T)
               ) ; end if - ss
            ) ; end repeat - fpt_list
            (setq fpt_list nil)
            (redraw)
         )
         (princ "\nEntity does not select.")
      ) ; end if - fpt_list
      (if comp (princ "\nCannot apply command this entity."))
   ) ; end while - f1
) ; end miv_main ()
(princ)