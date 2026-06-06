;; list tool

;; list block name
(defun c:LIST_BLOCK_NAME ( / ent name)
  (cadpl)
  (print ">> List Block Name")
  (lisp_init)
  (setvar "cmdecho" 0)
  (setq ent T)
  (while ent
     (setq ent (entsel))
     (if ent
       (progn
         (setq ent (entget (car ent)))
         (if (= (cdr (assoc 0 ent)) "INSERT")
            (progn
               (setq name (strcase (cdr (assoc 2 ent))))
               (terpri)
               (princ (strcat "Block name is " name "."))
            )
            (princ "\nSelect entity is not block.")
         )
       )
     ) ; end if
  ) ; end while
  (lisp_reco)
  (princ)
)

;; list layer name
(defun c:LIST_LAYER_NAME ( / ent name)
  (cadpl)
  (print ">> List Layer Name")
  (lisp_init)
  (setvar "cmdecho" 0)
  (setq ent T)
  (while ent
     (setq ent (entsel))
     (if ent
        (progn
           (setq ent (entget (car ent)))
           (setq name (strcase (cdr (assoc 8 ent))))
           (terpri)
           (princ (strcat "Layer name is " name "."))
        )
     )
  ) ; end while
  (lisp_reco)
  (princ)
)

;; list color number
(defun c:LIST_COLOR_NUMBER ( / ent name e_lay)
  (cadpl)
  (print ">> List Color Number")
  (lisp_init)
  (setvar "cmdecho" 0)
  (setq ent T)
  (while ent
     (setq ent (entsel))
     (if ent
        (progn
           (setq ent (entget (car ent)))
           (setq name (cdr (assoc 62 ent)))
           (if (not name)
              (setq e_lay (cdr (assoc 8 ent))
                    name (cdr (assoc 62 (tblsearch "layer" e_lay)))
              )
           )
           (setq name (strcase (col_numtostr name)))
           (terpri)
           (princ (strcat "Color name is " name "."))
        )
     )
  ) ; end while
  (lisp_reco)
  (princ)
)

;; list linetype name
(defun c:LIST_LINETYPE_NAME ( / ent name e_lay)
  (cadpl)
  (print ">> List Linetype Name")
  (lisp_init) 
  (setvar "cmdecho" 0)
  (setq ent T)
  (while ent
     (setq ent (entsel))
     (if ent
        (progn
           (setq ent (entget (car ent)))
           (setq name (cdr (assoc 6 ent)))
           (if (not name)
              (setq e_lay (cdr (assoc 8 ent))
                    name (cdr (assoc 6 (tblsearch "layer" e_lay)))
              )
           )
           (terpri)(princ (strcat "Linetype name is " name "."))
        )
     )
  ) ; end while
  (lisp_reco)
  (princ)
)

;; list text style
(defun c:LIST_TEXT_STYLE ( / ent name)
  (cadpl)
  (print ">> List Text Style")
  (lisp_init)
  (setvar "cmdecho" 0)
  (setq ent T)
  (while ent
     (setq ent (entsel))
     (if ent
        (progn
           (setq ent (entget (car ent)))
           (if (= (cdr (assoc 0 ent)) "TEXT")
              (progn
                 (setq name (strcase (cdr (assoc 7 ent))))
                 (terpri)
                 (princ (strcat "\nText style name is " name "."))
              )
              (princ "\nSelect entity is not text.")
           )
        )
     )
  )
  (lisp_reco)
  (princ)
)

;; list entity name
(defun c:LIST_ENTITY_NAME ( / ent name)
  (cadpl)
  (print ">> List Entity Name")
  (lisp_init)
  (setvar "cmdecho" 0)
  (setq ent T)
  (while ent
     (setq ent (entsel))
     (if ent
        (progn
           (setq ent (entget (car ent)))
           (setq name (strcase (cdr (assoc 0 ent))))
           (if (= name "INSERT") (setq name "BLOCK"))
           (terpri)
           (princ (strcat "Entity name is " name "."))
        )
     )
  )
  (lisp_reco)
  (princ)
)
(princ)