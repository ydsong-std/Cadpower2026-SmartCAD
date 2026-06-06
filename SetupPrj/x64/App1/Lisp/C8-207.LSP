; RAMP.LSP
; This routine constructs a ramp by 'extruding a profile
; along a polyline

(Defun c:3d_ramp (/ old_error sysvars undoit gridlist ramp getpath
                 quantize rampup midway split_poly ramp_points display)
   (cadpl)
   (print ">> Ramp Draw")
   (lisp_init) 
   (Setq
      fuzz    1e-6
      angfuzz 1e-2
      <-180   (* -1.0 Pi)
      <45     (* 0.25 Pi)
      <90     (* 0.5 Pi)
      <135    (* 0.75 Pi)
      <180    (* 1.0 Pi)
      <225    (* 1.25 Pi)
      <270    (* 1.5 Pi)
      <325    (* 1.75 Pi)
      <360    (* 2.0 Pi)
   )
   (Setq
      <and '(-4 . "<and")
      and> '(-4 . "and>")
      <or  '(-4 . "<or")
      or>  '(-4 . "or>")
      <not '(-4 . "<not")
      not> '(-4 . "not>")
      &    '(-4 . "&")
      &=   '(-4 . "&=")
   )

   (Defun display (verts)
      (MapCar
         '(Lambda (p1 p2) (GrDraw p1 p2 7))
         verts
         (CDR verts)
      )
   )

   (Defun midway (v0 v2 dist / p0 b0 p2 p1 b1 as a0 a2)
      (Setq
         p0 (CAR v0)
         b0 (CDR v0)
         p2 (CAR v2)
      )
      (If (Zerop b0)
         (Setq
            p1 (Polar p0 (Angle p0 p2) dist)
            b1 0.0
         )
         (Setq
            as (cbc_arcstat p0 p2 b0)
            a0 (Nth 2 as)
            a2 (Nth 3 as)
            a1 ((If (< a0 a2) + -)
                  a0
                  (/ dist (Nth 1 as))
               )
            p1 (cbc_unfuzz
                  (Polar (Nth 0 as) a1 (Nth 1 as))
                  fuzz
               )
            b0 (cbc_atob (- a1 a0))
            b1 (cbc_atob (- a2 a1))
         )
      )
      (List (Cons p0 b0) (Cons p1 b1))
   )

   (Defun split_poly (plist len / sofar v0 v1 head tlen)
      (If (Zerop len)
         (Setq len (+ fuzz fuzz))
      )
      (Setq
         sofar 0.0
         v0    (CAR plist)
         plist (CDR plist)
         v1    (CAR plist)
         head  Nil
      )
      (While (< sofar len)
         (If (<=
                (+
                   (Setq tlen (cbc_seglen (List v0 v1)))
                   sofar
                )
                len
             )
            ; add a whole segment
            (Progn
               (Setq
                  head  (Cons v0 head)
                  v0    v1
                  plist (CDR plist)
                  v1    (CAR plist)
                  sofar (+ sofar tlen)
               )
               (If (Or (Null plist) (Equal sofar len fuzz))
                  (Setq
                     head  (Reverse (Cons v0 head))
                     plist (Cons v0 plist)
                     sofar (+ len 1.0)
                  )
               )
            )
            ; add a part segment
            (Progn
               (If (Not (Equal sofar len fuzz))
                  (Setq
                     seg1  (midway v0 v1 (- len sofar))
                     head  (Reverse (Append (Reverse seg1) head))
                     plist (Cons (CADR seg1) plist)
                  )
               )
               (Setq sofar (+ len 1.0))
            )
         )
      )
      (If (= (Length plist) 1)
         (Setq plist (Append plist plist))
      )
      (List head plist)
   )

   (Defun ramp_points (plist pro_list / qlist p0 tandir0 pn tandirn
                       pro1_list)
      (Setq
         p0      (CAAR plist)
         tandir0 (CAR (cbc_tandirs plist))
         qlist   (cbc_reverse_poly plist)
         pn      (CAAR qlist)
         tandirn (CAR (cbc_tandirs qlist))
      )
      (If (Not verts)
         (Progn
            (Command
               ".ucs" "za" p0
               (Polar p0 tandir0 -0.25)
            )
            (Command ".ucs" "or" (List 0 h))
            (Setq
               verts (List
                        (MapCar
                           '(Lambda (v) (Trans (CAR v) 1 0))
                           pro_list
                        )
                     )
            )
            (Command ".ucs" "w")
            (display (CAR verts))
         )
      )
      (Command
         ".ucs" "za" pn
         (Polar pn tandirn 0.25)
      )
      (Command ".ucs" "or" (List 0 (+ h dh)))
      (Setq
         pro1_list (MapCar
                      '(Lambda (v) (Trans (CAR v) 1 0))
                      pro_list
                   )
      )
      (Command ".ucs" "w")
      (display pro1_list)
      pro1_list
   )

   (Defun rampup (plist plen / nsegs rlist qlist rise dh verts
                  n inp c_num)
      (Setq
         nsegs (GetVar "surftab1")
         slen  (/ plen nsegs)
      )
      (Setq rise (GetDist (CAAR plist) "\nElevation<1000>: "))
      (if (not rise) (setq rise 1000))
      (if (not @ramp_col) (setq @ramp_col "white"))
      (setq inp (atoi (col_strtonum @ramp_col)))
      (if (setq c_num (acad_colordlg inp))
         (setq @ramp_col (col_numtostr c_num))
      )
      (3d_slay @ramp_col)
      (setq dh   (/ rise nsegs)
            h    0.0
            n    0
      )
      (Repeat
         nsegs
         (Setq n (1+ n))
         (Setvar
            "modemacro" (Strcat
                           "Computing Segment "
                           (ItoA n)
                           ":"
                           (ItoA nsegs)
                        )
         )
         (Setq
            qlist (split_poly plist slen)
            plist (CADR qlist)
         )
         (Setq
            verts (Cons
                     (ramp_points (CAR qlist) pro_list)
                     verts
                  )
         )
         (Setq h (+ h dh))
      )
      (Setvar "modemacro" "Building Ramp")
      (Command
         ".3dmesh"
         (1+ nsegs)
         (Length pro_list)
      )
      (ForEach seg (Reverse verts)
         (Apply 'Command seg)
      )
      (command "change" (entlast) "" "p" "c" @ramp_col
               "la" (strcat "3d_" @ramp_col) "")
   )

   (Defun quantize (vlist / qlist stat c r sa ea nsegs da v1)
      (Setq v0 (CAR vlist))
      (ForEach v1 (CDR vlist)
         (Setq
            p0 (CAR v0)
            b0 (CDR v0)
            p1 (CAR v1)
         )
         (If (Zerop b0)
            (Setq qlist (Cons v0 qlist))
            (Progn
               (Setq
                  stat  (cbc_arcstat p0 p1 b0)
                  c     (Nth 0 stat)
                  r     (Nth 1 stat)
                  sa    (Nth 2 stat)
                  ea    (Nth 3 stat)
                  nsegs (GetVar "surftab2")
                  da    (/ (- ea sa) nsegs)
                  ba    (cbc_atob da)
               )
               (Repeat
                  nsegs
                  (Setq
                     p0    (cbc_unfuzz (Polar c sa r) fuzz)
                     qlist (Cons (Cons p0 ba) qlist)
                     sa    (+ sa da)
                  )
               )
            )
         )
         (Setq v0 v1)
      )
      (Setq qlist (Cons v0 qlist))
      (Reverse qlist)
   )

   (Defun getpath (use / esel ename ent)
      (Cond
         ((Null
             (Setq
                esel (EntSel (Strcat "\n선택 " use " : "))
             )
          )
            Nil
         )
         ((Progn
             (Setq
                ename (CAR esel)
                ent   (EntGet ename)
             )
             (Not
                (And
                	(OR
                   		(= (cbc_item 0 ent) "POLYLINE")
                   		(= (cbc_item 0 ent) "LWPOLYLINE")
                   	)
                    (Not (cbc_bitset 112 (cbc_item 70 ent)))
                )
             )
          )
            (Prompt
               "\nSelected entity is not a Polyline."
            )
         )
         ((Not
             (Equal (cbc_item 210 ent) '(0 0 1) FUZZ)
          )
            (Prompt
               "\nThe entity is not parallel to the WCS."
            )
         )
         (T esel)
      )
   )

   (Defun ramp (/ profile ipnt path path_list path_length worlducs
   )
      (If (Zerop
             (Setq worlducs (GetVar "worlducs"))
          )
         (Progn
            (Prompt
               "\n*** Switching to the WCS ***"
            )
            (Command ".ucs" "w")
         )
      )
      (Cond
         ((Null
             (Setq profile (getpath "ramp section"))
          )
         )
         ((Progn
             (Redraw (CAR profile) 3)
             (InitGet 1)
             (setvar "osmode" 2)
             (Setq
                ipnt (getpoint "\n기준점: ")
                path (getpath "path curve")
                su1  (getint "\nSurftab1 number <30>: ")
                su2  (getint "\nSurftab2 number <50>: ")
             )
             (if (not su1) (setq su1 30))
             (if (not su2) (setq su2 50))
             (setvar "osmode" 0)
             (setvar "surftab1" su1)
             (setvar "surftab2" su2)
             (Redraw (CAR profile) 4)
             (Null path)
          )
         )
         (T
            (Setq
               path_list   (cbc_closest
                              (cbc_vblist (CAR path))
                              (CADR path)
                           )
               path_length (cbc_perimeter path_list)
            )
            (Command ".ucs" "or" ipnt)
            (Setq
               pro_list (quantize (cbc_vblist (CAR profile)))
            )
            (Command ".ucs" "w")
            (Setvar "blipmode" 0)
            (rampup path_list path_length)
         )
      )
   )
   (setq surf1 (getvar "surftab1"))
   (setq surf2 (getvar "surftab2"))
   (If (cbc_notrans)
      (Progn
         (Setq old_error *Error* *Error*   cbc_error)
         (setq undoit    T)
         (cbc_pushvars
            '(("cmdecho" . 0)
               ("osmode" . 0)
               ("elevation" . 0)
               ("thickness" . 0)
               ("modemacro")
               ("highlight")
               ("blipmode")
            )
         )
         (Setq gridlist (cbc_grids))
         (Command ".undo" "group")
         (ramp)
         (cbc_gridr gridlist)
         (Command ".undo" "end")
         (cbc_popvars)
      )
   )
   (setvar "surftab1" surf1)
   (setvar "surftab2" surf2)
   (lisp_reco)
   (Princ)
)

(Defun cbc_arcstat (p0 p1 bulge / d01 ang a01 a1c r c ac0 ac1)
   (If (Zerop bulge)
      (List
         Nil
         Nil
         Nil
         Nil
         (Angle p0 p1)
         (Angle p0 p1)
      )
      (Progn
         (Setq
            d01 (Distance p0 p1)
            ang (cbc_btoa bulge)
            a01 (Angle p0 p1)
            a1c (* 0.5 (- <180 ang))
            r   (/ (* 0.5 d01) (Cos a1c))
            c   (cbc_unfuzz (Polar p0 (+ a1c a01) r) fuzz)
            ac0 (Angle c p0)
            ac1 (+ ac0 ang)
         )
         (List
            c
            (Abs r)
            ac0
            ac1
            (+ ac0 (sgn bulge <90))
            (+ ac1 (sgn bulge <90))
         )
      )
   )
)

(Defun cbc_unfuzz (alist fz)
   (MapCar
      '(Lambda (x) (round x fz))
      alist
   )
)

(Defun cbc_atob (a) (tan (* 0.25 a)))

(Defun cbc_seglen (plist / p0 1 b atanb d/2 r)
   (Setq
      p0 (CAAR plist)
      b  (CDAR plist)
      p1 (CAADR plist)
   )
   (Cond
      ((Null p1) 0)
      ((Zerop b) (Distance p0 p1))
      (T
         (Setq
            atanb (Atan b)
            d/2   (* 0.5 (Distance p0 p1))
            r     (/ d/2 (Sin (* 2.0 atanb)))
         )
         (Abs (* r 4.0 atanb))
      )
   )
)

(Defun cbc_tandirs (plist / p0 p1 b a1 a2)
   (Setq
      p0 (CAAR plist)
      b  (CDAR plist)
      p1 (CAADR plist)
      a1 (Angle p0 p1)
      a2 (* 2.0 (Atan b))
   )
   (Cons (- a1 a2) (+ a1 a2))
)

(Defun cbc_reverse_poly (plist / b0 b-1)
   (Setq b0 (CDAR plist))
   (Reverse
      (MapCar
         '(Lambda
            (v0)
            (Setq b-1 b0 b0 (CDR v0))
            (Cons (CAR v0) (- b-1))
         )
         plist
      )
   )
)

(Defun cbc_item (n l) (CDR (Assoc n l)))

(Defun cbc_bitset (A B)
   (/= 0 (LogAnd A B))
)

(Defun cbc_closest (plist pnt)
   (If (<=
          (Distance pnt (CAAR plist))
          (Distance pnt (CAR (Last plist)))
       )
      plist
      (cbc_reverse_poly plist)
   )
)

(Defun cbc_vblist (pname / ent ename closed plist)
   (Setq
      ent    (EntGet pname)
      ename  pname
      closed (cbc_bitset 1 (cbc_item 70 ent))
   )
   (While (=
             "VERTEX"
             (cbc_item
                0
                (Setq
                   ename (EntNext ename)
                   ent   (EntGet ename)
                )
             )
          )
      (If (Not (cbc_bitset 16 (cbc_item 70 ent))) ; not a spline control point
         (Setq
            v     (Cons
                     (cbc_unfuzz
                        (Trans (cbc_item 10 ent) pname 1)
                        fuzz
                     )
                     (cbc_item 42 ent)
                  )
            plist (Cons
                     v
                     (If (Not (Equal (CAR v) (CAAR plist) fuzz))
                        plist
                        (CDR plist) ; discard zero length segments
                     )
                  )
         )
      )
   )
   (If closed
      (Setq plist (Cons (Last plist) plist))
   )
   (Reverse plist)
)

(Defun cbc_perimeter (plist / perim)
   (Setq perim 0.0)
   (While plist
      (Setq
         perim (+ (cbc_seglen plist) perim)
         plist (CDR plist)
      )
   )
   perim
)

(Defun cbc_notrans ()
   (Cond
      ((Zerop
          (LogAnd
             (GetVar "cmdactive")
             (+ 1 2 4 8)
          )
       )
      )
      ((Alert
          "This command may not be invoked transparently."
       )
      )
   )
)

(Defun cbc_pushvars (vlist / pair name)
   (ForEach pair vlist
      (Setq name (Strcase (CAR pair) T))
      (If (Not (Assoc name sysvars))
         (Setq
            sysvars (Cons (Cons name (GetVar name)) sysvars)
         )
      )
      (If (CDR pair) (Setvar name (CDR pair)))
   )
)

(Defun cbc_grids ()
   (if (= 1 (getvar "tilemode"))
      (MapCar
         '(Lambda
            (vp / tmp)
            (Setvar "cvport" vp)
            (Setq
               tmp (List
                      vp
                      (GetVar "gridmode")
                      (GetVar "ucsicon")
                      (GetVar "ucsfollow")
                   )
            )
            (Setvar "gridmode" 0)
;            (Setvar "ucsicon" 0)
            (Setvar "ucsfollow" 0)
            tmp
         )
         (MapCar 'CAR (cbc_rotate (Vports)))
      )
   )
)

(Defun cbc_gridr (glist)
   (MapCar
      '(Lambda
         (vp)
         (Setvar "cvport" (CAR vp))
         (Setvar "gridmode" (CADR vp))
         (Setvar "ucsicon" (CADDR vp))
         (Setvar "ucsfollow" (CADDDR vp))
      )
      glist
   )
)

(Defun cbc_popvars (/ pair)
   (ForEach pair sysvars
      (Setvar (CAR pair) (CDR pair))
   )
   (Setq *Error* old_error)
   (Setq sysvars Nil)
)

(Defun cbc_error (s)
   (If (Not
          (Member
             S
             '("Function cancelled" "console break")
          )
       )
      (Alert s)
   )
   (setvar "surftab1" surf1)
   (setvar "surftab2" surf2)
   (Setvar "cmdecho" 0)
   (Command ".undo" "end")
   (If undoit
      (Progn
         (Command ".undo" "1")
         (Setq undoit Nil)
      )
   )
   (popvars)
   (Princ)
)

(Defun cbc_rotate (alist)
   (If alist
      (Append (CDR alist) (List (CAR alist)))
   )
)

(Defun round (x y)
   (trunc (+ x (sgn x (* 0.5 (abs y)))) y)
)

(Defun sgn (x y)
   (Cond
      ((Minusp x) (- y))
      ((Zerop x) 0)
      (y)
   )
)

(Defun trunc (x y)
   (* (Fix (/ x y)) y)
)

(Defun cbc_btoa (b) (* 4.0 (Atan b)))
(Defun tan (x) (/ (Sin x) (Cos x)))

(princ)
