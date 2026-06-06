(defun c:BLOCK_CHANGE()
 (cadpl)
 (print ">> Block Change Tool")
 (lisp_init)
 (setvar "cmdecho" 0)
 (setq ss nil)
  (setq retcod 3)
  (while (> retcod 1)
     (setq ttt nil)
     (setq blch_id (load_dialog "blch.dcl"))
     (if (not (new_dialog "blch" blch_id))
      (exit))

        (setq kk (tblnext "block" T))
         (if kk
           (progn
              (while kk
               (setq dd (cdr (assoc 2 kk)))
               (if (/= (ascii dd) 42)
                 (setq ttt (append ttt (list dd)))
               )
               (setq kk (tblnext "block"))
              )
            )
           (alert "현 도면에 Block이 없습니다.")
          )
          (if ttt
             (progn
          (cadp_box "bb" ttt)

   (if oo1 (set_tile "oo1"  "1") (set_tile "n1n" "1"))

   (if oo (set_tile "oo" oo) (set_tile "oo" "None"))
   (if nn (set_tile "nn" nn) (set_tile "nn" "None"))

   (setq num (- (length ttt) (length (member oo ttt))))


   (action_tile "bb" "(setq bb (read $value))(_ttt)")
   (action_tile "ss" "(done_dialog 2)")
   (action_tile "oo1" "(setq oo1 T)")
   (action_tile "n1n" "(setq oo1 nil)")
   (action_tile "oo" "(setq oo $value)")
   (action_tile "nn" "(setq nn $value)")


       (setq retcod (start_dialog))
        (if (= retcod 2)
           (progn
               (if oo1 (setq oo (ss1)) (setq nn (ss1)))
           )
        )
        (if (= retcod 1)
          (progn
                 (setq mc 0)
                 (setq lll (length ttt))
                 (setq lo (read oo))
                 (setq uuu nil)
             (repeat lll
                (setq nn2 (read (nth mc ttt)))
                (if (= nn2 lo) (setq uuu T)(setq re T))
                (setq mc (+ mc 1))
             )
           (if (or (/= uuu T) (= uuu nil))
             (progn (setq retcod 3)(alert "Old block can not found."))
             (progn
           (if (or (= nn nil) (= oo nil))
             (progn (setq retcod 5)(alert "Old and New block name is null string.")
             )
             (progn
               (setq nn11 (strcat nn ".dwg"))
               (if (findfile nn11)
                 (progn
                   (setq oo1 (strcat oo "=" nn))
                   (setq hh nil)
                   (command "insert" oo1 "0,0" "" "" "" )
                   (command "erase" (entlast) "")
                 )
                 (progn
                           (setq mc 0)
                           (setq lll (length ttt))
                           (setq lo (read nn))
                           (setq uuu nil)
                       (repeat lll
                          (setq nn2 (read (nth mc ttt)))
                          (if (= nn2 lo) (setq uuu T)(setq re T))
                          (setq mc (+ mc 1))
                       )
                   (if (or (/= uuu T) (= uuu nil))
                       (progn (setq retcod 0)(alert "New block can not found"))
                     (progn
                   (initget 1 "Yes No")
                   (princ (strcat "\nDo you want to make wblock with " nn))
                   (setq ff (getkword " ? (Yes / No): "))
                     (if (= ff "Yes")
                          (progn
                                (setq mm 0)
                                (setq nn1 (read nn))
                                (setq lll (length ttt))
                                (setq kkk nil)
                                (repeat lll
                                   (setq nn2 (read (nth mm ttt)))
                                   (if (= nn2 nn1) (setq kkk T))
                                   (setq mm (+ mm 1))
                                )
                                 (if kkk
                                   (progn
                                    (command "wblock" nn nn )
                                    (setq oo1 (strcat oo "=" nn))
                                    (setq hh nil)
                                    (command "insert" oo1 "0,0" "" "" "" )
                                    (command "erase" (entlast) "")
                                   )
                                   (progn
                                     (alert "New block file can not found.")
                                     (setq retcod 5)
                                    ) ; progn
                                 ) ;if kkk
                           ) ;progn
                       ) ; if yes
                     ); progn
                   ) ; if uuu  ort
                  ) ;progn
                ) ; if find file
              );progn
           );if oo nil nn nil
         );progn
          ) ; progn
        ) ; if uuu
         ) ;if kk nil
         ))
    ) ;while
 (done_dialog blch_id)
 (lisp_reco)
 (princ)
)


(defun ss1 ()
           (setq s-1 (entsel))
           (if s-1
             (progn
                (setq s-2 (entget (car s-1)))
                (setq s-3 (cdr (assoc 0 s-2)))
                (if (= s-3 "INSERT" )
                    (setq s-4 (cdr (assoc 2 s-2)))
                    (alert "Selected entity is not block.")
                 )
              )
              (alert "Entity does not select.")
            )
)

(defun _ttt ()
     (if oo1
        (progn
         (setq oo (nth bb ttt))
         (if oo (set_tile "oo" oo) (set_tile "oo" "None"))
        )
        (progn
         (setq nn (nth bb ttt))
         (if nn (set_tile "nn" nn) (set_tile "nn" "None"))
        )
     )
)
