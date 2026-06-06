(defun C:ALL_BYLAYER ()
  (cadpl)
  (print ">> All Bylayer")
  (lisp_init)
  (setvar "cmdecho" 0)
  
  (command "chprop" (SSGET "X" '()) "" "c" "bylayer" "")
  (command "chprop" "p" "" "lt" "bylayer" "")
  
  (lisp_reco)
  (princ)
)