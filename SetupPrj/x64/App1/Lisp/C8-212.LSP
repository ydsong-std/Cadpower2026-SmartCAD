;; 3D drawing insert

(defun c:3d_3di ( / iname hg)
   (cadpl)
  (print ">> 3D Drawing Insert")
  (lisp_init)
   (setvar "cmdecho" 0)
   (setq iname (getfiled "Select 3D file" "" "dwg" 8))
   (if iname
      (progn
         (initget 1)
         (setq hg (getdist "\nInsert elevation: "))
         (setq hg (list 0 0 hg))
         (command "insert" iname hg "1" "1" "0")
      )
   )
  (lisp_reco)
  (princ)

)
