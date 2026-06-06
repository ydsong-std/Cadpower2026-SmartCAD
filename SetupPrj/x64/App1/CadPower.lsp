;------------------------------------------------------------------------------
; CadPower.lsp for CADPOWER R10
;	- by lado - 2002/05/17
; 

(defun S::STARTUP () (auto_cpstart) )

(defun auto_cpstart ()
	(princ "\n프로그램 초기화중...")
	
	(princ ".")

	(path_seek)

	(princ ".")

	(if (null c:ZOOM_ALL) (load "key_mac"))
	(cadpower_startup)
	(princ ".")

	;; open or new --------------- 실행화일에서 판단
	(princ "..OK!!!")
	;(C:DDSTART)

	(princ)
)

(defun path_seek()
	(setq cadp_path (PathSeek)) ; PathSeek - ADSRX Command...
)

;;------------------------------------------------------------------------------
(defun CADPL()
  (if (= -1 (C:CADP__LOCK)) (exit)) ; C:CADP__LOCK - ADSRX Command...
  (princ)
)

(defun cadpower_startup ()
 ;(CADPL)
 (setvar "sortents" 127)
 ;(setq dftname (substr (getvar "acadprefix") 1 9))
 
 (load "common") ; added by lado

 ;(autoload "cd" '("cdt"))
 (autoload "cd" '("Cloud_Draw"))
 
 (autoload "3da" '( "3Dto2D_Elev" "3Dto2D_Plan" "FACE_INVISIBLE" "SINGLE_FACE_INVISIBLE" "AUTO_VIEW" 
 "WORK_VIEW" "WALL_THICK" "RAMP_DRAW" "ROOF_DRAW" "3D_HATCH_DRAW" "PERSPECT_VIEW" 
 "3D_P_P" "3D_F_F" "3D_L_L" "3D_U_U" "MAX_VIEW" "MIN_VIEW" "WALK_THROUGH" "SCRIPT_RUN" 
 "WALK_LINE_DRAW" "3D_DWG_INSERT" "3D_STAIR_DRAW" "3D_DOOR_DRAW" "3d_DOOR_CHANGE" 
 "3D_WINDOW_DRAW" "MULTI_FACE_MAKE"  "3D_ELEVATOR_DRAW" "3D_BALCONY_DRAW" 
  "PLOT_LAYOUT" "UCS_CONTROL")) ;삭제 "MAT_ASSIGN"
  
 ;(autoload "c8-113" '( "SMM" "TT" ))
 (autoload "c8-113" '( "SLID_MENU_MAKE" )) ;삭제  "TT"
  
 ;삭제 (autoload "pw_scr.lsp" '( "autokey" ))

 ;;===== TOOLS MENU ========
  
 ;(autoload "c8-002" '("liu"))
 (autoload "c8-002" '("Limits_Update"))
 
 ;(autoload "c8-003" '("lie" "lil" "lis" "lib" "lic" "lit"))
 (autoload "c8-003" '("List_Entity_Name" "List_Layer_Name" "List_Text_Style" 
 		"List_Block_Name" "List_Color_Number" "List_Linetype_Name"))
 	
 ;(autoload "c8-004" '("ops"))
 (autoload "c8-004" '("APERTURE_PICKBOX"))
 
 ;(autoload "c8-005" '("sua"))
 (autoload "c8-005" '("Snap_Ucs_Mode"))
 
 ;;===== DRAW MENU ========
 
 ;(autoload "c8-010" '("bod"))
 (autoload "c8-010" '("BOX_DRAW"))
 
 ;(autoload "c8-012" '("sbd"))
 (autoload "c8-012" '("BSB_Draw"))	;Beam,Steel,Bar
 
 ;(autoload "c8-013" '("eed"))
 (autoload "c8-013" '("Escalator_Elev_Draw"))
 
 ;(autoload "c8-014" '("epd"))
 (autoload "c8-014" '("ESCALATOR_PLAN_DRAW"))
 
 ;(autoload "c8-015" '("ded"))
 (autoload "c8-015" '("DOOR_ELEV_DRAW"))
 
 ;(autoload "c8-016" '("dsd"))
 (autoload "c8-016" '("DOOR_SECTION_DRAW"))
 
 ;(autoload "c8-017" '("wed"))
 (autoload "c8-017" '("WINDOW_ELEV_DRAW"))
 
 ;(autoload "c8-018" '("wsd"))
 (autoload "c8-018" '("WINDOW_SECTION_DRAW"))
 
 ;;===== MODI MENU ========
 
 ;(autoload "c8-020" '("mb" "mb2"))
 (autoload "c8-020" '("MULTI_BREAK" "MULTI_BREAK2"))
 
 ;(autoload "c8-021" '("mc"))
 (autoload "c8-021" '("MULTI_COPY"))
 
 ;(autoload "c8-022" '("me"))
 (autoload "c8-022" '("MULTI_EXTEND"))
 
 ;(autoload "c8-023" '("mf"))
 (autoload "c8-023" '("MULTI_FILLET"))
 
 ;(autoload "c8-024" '("mm"))
 (autoload "c8-024" '("MULTI_MOVE"))
 
 ;(autoload "c8-025" '("mo"))
 (autoload "c8-025" '("MULTI_OFFSET"))
 
 ;(autoload "c8-027" '("ms"))
 (autoload "c8-027" '("MULTI_STRETCH"))
 
 ;(autoload "c8-028" '("ms2"))
 (autoload "c8-028" '("MULTI_STRETCH2"))
 
 ;(autoload "c8-029" '("mtr"))
 (autoload "c8-029" '("Multi_Trim"))
 
 ;(autoload "c8-032" '("cw"))
 (autoload "c8-032" '("CHANGE_WIDTH"))
 
 ;(autoload "c8-033" '("le" "be" "ce" "ae"))
 (autoload "c8-033" '("LAYER_ERASE" "BLOCK_ERASE" "COLOR_ERASE" "ALL_ERASE"))

 ;(autoload "c8-037" '("bc"))
 (autoload "c8-037" '("Area_Cut"))
 
 ;(autoload "c8-038" '("RC"))
 (autoload "c8-038" '("ROTATE_COPY"))
 
 ;(autoload "c8-039" '("sf"))
 (autoload "c8-039" '("ENTITY_FILLET"))
 
 ;(autoload "c8-040" '("oc"))
 (autoload "c8-040" '("Overturn_COPY"))
 
 ;(autoload "c8-041" '("ee"))
 (autoload "c8-041" '("ENTITY_EDIT"))
 
 ;(autoload "c8-042" '("sct" "rsc"))
 (autoload "c8-042" '("SCALE_CHANGE" "REF_SCALE_CHANGE"))
 
 ;(autoload "c8-043" '("fm"))
 (autoload "c8-043" '("OFFSET_MOVE"))
 
 ;(autoload "c8-044" '("ple"))
 (autoload "c8-044" '("LINE_TO_PLINE"))
 
 ;(autoload "c8-045" '("pel"))
 (autoload "c8-045" '("POINT_EXTEND_LINE"))
 
 ;;===== DISP MENU ========
 ;(autoload "c8-047" '("z1" "z2" "z3" "z4" "z5" "zx" "zb"))
 (autoload "c8-047" '("ZOOM_1" "ZOOM_2" "ZOOM_3" "ZOOM_4" "ZOOM_5" "ZOOM_X" "ZOOM_BOX"))
 
 ;;===== SETT MENU ========
 ;(autoload "c8-049" '("lc" "cc" "chy" "che" "chk" "chp" "cht" "chh" "chs"))
 (autoload "c8-049" '("CHANGE_COLOR" "CHANGE_LINETYPE" "CHANGE_ELEV" "CHANGE_THICK" 
 "CHANGE_POINT" "CHANGE_TEXT" "CHANGE_HEIGHT" "CHANGE_STYLE")) ;서소장님 "CHANGE_LAYER"
 
 ;(autoload "c8-052" '("pli"))
 (autoload "c8-052" '("PLOT_INFO"))
 
 ;;===== TEXT MENU ========
 ;(autoload "c8-058" '("tcm"))
 (autoload "c8-058" '("TEXT_CUT_MERGE"))
 
 ;(autoload "c8-059" '("snt"))
 (autoload "c8-059" '("SMALL_NUMBER_TEXT"))
 
 ;(autoload "c8-062" '("wst"))
 (autoload "c8-062" '("WINDOW_SYMBOL_TEXT"))
 
 ;(autoload "c8-066" '("ts" "ct"))
 (autoload "c8-066" '("TEXT_STR_MOD")) ;C로 변환 "ts"))
 
 ;(autoload "c8-067" '("tst" "tjm"))
 (autoload "c8-067" '("TEXT_STYLE_MODIFY" "TEXT_JUSTIFY_MODIFY"))
 
 ;(autoload "c8-068" '("twf"))
 (autoload "c8-068" '("TEXT_WIDTH_FACTOR"))
 
 ;(autoload "c8-069" '("ltt" "tro" "tee")) 
 (autoload "c8-069" '("LINE_TEXT_DRAW" "TEXT_ROTATE" "Text_Explode")) 
 
 ;(autoload "c8-071" '("ttd"))
 (autoload "c8-071" '("TEXT_SELECT_DRAW"))

 ;(autoload "c8-075" '("tc" "sts"))
 (autoload "c8-075" '("SELECT_TEXT_STYLE")) ;C로 변환 "TEXT_CHANGE"
 
 ;;===== LA & BL MENU ========

 ;(autoload "c8-082" '("alb"))
 (autoload "c8-082" '("ALL_BYLAYER"))
 
 ;(autoload "c8-083" '("mbe"))
 (autoload "c8-083" '("MIRROR_EXPLODE"))
 
 ;(autoload "c8-085" '("bem"))
 (autoload "c8-085" '("BLOCK_EXPLODE_MODIFY"))
 
 ;(autoload "c8-086" '("bm"))
 (autoload "c8-086" '("BLOCK_MODIFY"))
 
 ;(autoload "c8-087" '("bct"))
 (autoload "c8-087" '("BLOCK_COUNT"))
 
 ;(autoload "c8-088" '("csn" "csf" "ceo"))
 (autoload "c8-088" '("COLOR_SELECT_ON" "COLOR_SELECT_OFF" "COLOR_EXCEPT_OFF"))
 
 ;(autoload "c8-089" '("bch"))
 (autoload "c8-089" '("BLOCK_CHANGE"))
 
 ;(autoload "c8-090" '("mbi"))
 (autoload "c8-090" '("MULTI_BLOCK_INSERT"))
 
 ;;===== LIBR MENU ======
 ;(autoload "c8-091" '("3bc" "lbc" "sim_det" "det_sim"))
 (autoload "c8-091" '("3D_BLOCK_CHANGE" "LIBRARY_BLOCK_CHANGE" "SIMPLE_TO_DETAIL" "DETAIL_TO_SIMPLE"))
 
 ;(autoload "c8-061" '("lub"))
 (autoload "c8-061" '("User_Library"))
 
 ;;===== GTOOLS MENU ========
 ;(autoload "c8-093" '("ac"))
 (autoload "c8-093" '("AREA_CALCULATE"))
 
 ;(autoload "c8-094" '("ns" "ws"))
 (autoload "c8-094" '("NUMBER_SUM" "WRITE_SUM"))
 
 ;(autoload "c8-095" '("cma"))
 (autoload "c8-095" '("CADASTRAL_MAP_AREA"))
 
 ;(autoload "c8-096" '("apy"))
 (autoload "c8-096" '("AREA_PY"))
 
 ;(autoload "c8-100" '("fmt"))
 (autoload "c8-100" '("FILE_MAKE_TOOLS"))
 
 ;(autoload "c8-101" '("itd" "truss1"))
 (autoload "c8-101" '("TRUSS_DRAW" "truss1"))
 
 ;(autoload "c8-102" '("ibd")) ;삭제 "ang_br"))
 (autoload "c8-102" '("Brace_Draw")) ;삭제 "ang_br"))
 
 ;(autoload "c8-103" '("iad")) ;삭제 "ang"))
 (autoload "c8-103" '("Angle_Draw")) ;삭제 "ang"))
 
 ;(autoload "c8-104" '("igd"))
 (autoload "c8-104" '("Girder_Draw"))
 
 ;(autoload "c8-105" '("ssd"))
 (autoload "c8-105" '("Slab_Beam_DRAW"))
 
 ;(autoload "c8-106" '("bsd"))
 (autoload "c8-106" '("BEAM_SECTION_DRAW"))
 
 ;(autoload "c8-107" '("cws"))
 (autoload "c8-107" '("CURTAIN_WALL_CEIL"))
 
 ;(autoload "c8-108" '("enl"))
 (autoload "c8-108" '("ENTITY_LENGTH"))
 
 ;(autoload "c8-109" '("dld"))
 (autoload "c8-109" '("DRLIST_DRAW"))
 
 ;(autoload "c8-112" '("bgd" "pgd"))
 (autoload "c8-112" '("BOX_GRID_DRAW" "POINT_GRID_DRAW"))
 
 ;(autoload "c8-060" '("bld"))
 (autoload "c8-060" '("BEAM_LIST_DRAW"))
 
 ;(autoload "c8-030" '("cld"))
 (autoload "c8-030" '("Column_List_Draw"))
 
 ;;===== 3D TOOLS MENU ========
 ;(autoxload "site" '("mesh"))
)