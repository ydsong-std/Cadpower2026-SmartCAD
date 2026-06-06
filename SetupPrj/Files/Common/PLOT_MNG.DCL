plot_mng
: dialog {
   label = "플롯 매니저";
   : row {
      : column {
         : list_box {
            label = "출력할 파일";
            key   = "dwg";
            width = 35;
         }
         : row {
            : button {
               label = "폴더 선택...";
               key   = "sdwg";
            }
            : button {
               label = "목록 삭제";
               key   = "ddwg";
            }
         }
	 	: popup_list {
        	label = "플로터";
        	key   = "wplt";
     	}
     	: row {
			: button {label = "스크립트 생성"; key = "pc";}
			: button {label = "스크립트 수정"; key = "pm";}
			: button {label = "스크립트 삭제"; key = "pd";}
     	}
      }
      : column {
         key = "params";
         : boxed_column {
            : row {
               : edit_box {
                  label = "축척";
                  key   = "xs";
               }
               : edit_box {
                  label = "=";
                  key   = "ys";
              }
            }
            : toggle {
               label = "축척에 맞추기";
               key   = "fs";
            }
         }
         : boxed_radio_row {
            label = "회전";
            : radio_button {label = "0" ; key = "r0";}
            : radio_button {label = "90" ; key = "r90";}
            : radio_button {label = "180" ; key = "r180";}
            : radio_button {label = "270" ; key = "r270";}
         }
         : row {
            : edit_box {label = "X 기준점" ; key = "ox";}
            : edit_box {label = "Y 기준점" ; key = "oy";}
         }
         : radio_row {
            label = "플롯 영역";
            : radio_button {label = "화면표시" ; key = "d";}
            : radio_button {label = "범위" ; key = "e";}
            : radio_button {label = "한계" ; key = "l";}
         }
      }
   }
   spacer_1;
   ok_cancel;
}
plot_usr										  
: dialog {
   label = "PLOTTER USER DEFINE";
   : column {
		: list_box {label = "Plotter Script" ; key = "ps";}
		: row {
			: button {width = 5; label = "File Name" ; key = "fn";}
			: button {width = 5; label = "Plot What" ; key = "pw";}	
			: button {width = 5; label = "Origin" ; key = "or";}	
			: button {width = 5; label = "Rotate" ; key = "ro";}
			: button {width = 5; label = "fit flag" ; key = "ff";}				
		}
		: row {
			: edit_box {label = "Instruct :" ; key = "in";}	
			: button {label = "Insert" ; key = "ins";}
			: button {label = "Delete" ; key = "del";}
		}
		: row {
			: text {label = "Plot Name :";key = "cpd";width = 3;}
			: edit_box {width = 15; key = "pd";}
			: text {label = "Save File Name :";key = "cpfn";width = 3;}
			: edit_box {width = 5; key = "pfn";}
			: text {label = ".PLM";width = 3;}
		}
	}
   	spacer_1;
   	ok_cancel;
}
