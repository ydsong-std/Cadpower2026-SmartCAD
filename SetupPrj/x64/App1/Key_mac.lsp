(defun C:ARRAY_RECT  () ;AR
	(setvar "cmdecho" 0) (princ "(KEY)ARRAY - Rect")     (setq ss (ssget)) (if ss (command "_.ARRAY" "_p" "" "_R")) (princ)
)
(defun C:ARRAY_POLAR  () ;AP
	(setvar "cmdecho" 0) (princ "(KEY)ARRAY - Polar")    (setq ss (ssget)) (if ss (command "_.ARRAY" "_p" "" "_p")) (princ)
)
(defun C:OSNAP_NONE  () ;ON
	(setvar "cmdecho" 0) (princ "(KEY)OSNAP - None")     (command "_.osnap" "_none")    (princ)
)
(defun C:OSNAP_END  () ;OE
	(setvar "cmdecho" 0) (princ "(KEY)OSNAP - End")      (command "_.osnap" "_end")     (princ)
)
(defun C:OSNAP_MID  () ;OM
	(setvar "cmdecho" 0) (princ "(KEY)OSNAP - Mid")      (command "_.osnap" "_mid")     (princ)
)
(defun C:OSNAP_INT  () ;OI
	(setvar "cmdecho" 0) (princ "(KEY) OSNAP - Int")     (command "_.osnap" "_int")     (princ)
)
(defun C:OSNAP_PER_INT () ;OPI
	(setvar "cmdecho" 0) (princ "(KEY) OSNAP - Per,Int") (command "_.osnap" "_per,int") (princ)
)
(defun C:OSNAP_END_INT () ;OEI
	(setvar "cmdecho" 0) (princ "(KEY) OSNAP - End,Int") (command "_.osnap" "_end,int") (princ)
)
(defun C:VIEW_SAVE  () ;VS
	(setvar "cmdecho" 0) (princ "(KEY) VIEW - Save")     (command "_.view" "_s")        (princ)
)
(defun C:VIEW_RESTORE  () ;VR
	(setvar "cmdecho" 0) (princ "(KEY) VIEW - Restore")  (command "_.view" "_r")        (princ)
)
(defun C:POP_1 ()   (menucmd  "p1=*") (princ "\n Pop-up menu action. 1") (princ))
(defun C:POP_2 ()   (menucmd  "p2=*") (princ "\n Pop-up menu action. 2") (princ))
(defun C:POP_3 ()   (menucmd  "p3=*") (princ "\n Pop-up menu action. 3") (princ))
(defun C:POP_4 ()   (menucmd  "p4=*") (princ "\n Pop-up menu action. 4") (princ))
(defun C:POP_5 ()   (menucmd  "p5=*") (princ "\n Pop-up menu action. 5") (princ))
(defun C:POP_6 ()   (menucmd  "p6=*") (princ "\n Pop-up menu action. 6") (princ))
(defun C:POP_7 ()   (menucmd  "p7=*") (princ "\n Pop-up menu action. 7") (princ))
(defun C:POP_8 ()   (menucmd  "p8=*") (princ "\n Pop-up menu action. 8") (princ))
(defun C:POP_9 ()   (menucmd  "p9=*") (princ "\n Pop-up menu action. 9") (princ))
(defun C:POP_0 ()   (menucmd "p10=*") (princ "\n Pop-up menu action. 10")(princ))
(defun C:ZOOM_ALL      ()  (setvar "cmdecho" 0) (princ "(KEY) ZOOM - All")      (command "ZOOM" "A") (princ))
(defun C:ZOOM_DYNAMIC  ()  (setvar "cmdecho" 0) (princ "(KEY) ZOOM - Dynamic")  (command "ZOOM" "D") (princ))
(defun C:ZOOM_EXTENTS  ()  (setvar "cmdecho" 0) (princ "(KEY) ZOOM - Extents")  (command "ZOOM" "E") (princ))
(defun C:ZOOM_WINDOW   ()  (setvar "cmdecho" 0) (princ "(KEY) ZOOM - Window")   (command "ZOOM" "W") (princ))
(defun C:ZOOM_PREVIOUS ()  (setvar "cmdecho" 0) (princ "(KEY) ZOOM - Previous") (command "ZOOM" "P") (princ))

(defun lib (a b) (command (strcat "LIB" (itoa a) (itoa b))) (princ) ) ; added by lado

(defun C:DansunText () (command "dtext" "s" "whgtxt") (princ) ) ; added by lado
(defun C:BoksunText () (command "dtext" "s" "whgdtxt") (princ) ) ; added by lado
(defun C:BatangText () (command "dtext" "s" "πŸ≈¡√º") (princ) ) ; added by lado
(defun C:DodumText () (command "dtext" "s" "µ∏øÚ√º") (princ) ) ; added by lado
(defun C:GulimText () (command "dtext" "s" "±º∏≤√º") (princ) ) ; added by lado