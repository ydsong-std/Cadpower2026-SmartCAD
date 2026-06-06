plot_mng
: dialog {
   label = "PLOT MANAGER";
   : row {
      : column {
         : list_box {
            label = "Drawings to Plot";
            key   = "dwg";
            width = 35;
         }
         : row {
            : button {
               label = "Directory Select...";
               key   = "sdwg";
            }
            : button {
               label = "Remove Entry";
               key   = "ddwg";
            }
         }
	 	: popup_list {
        	label = "Plotter";
        	key   = "wplt";
     	}
     	: row {
			: button {label = "Plot Create"; key = "pc";}
			: button {label = "Plot Modify"; key = "pm";}
			: button {label = "Plot Delete"; key = "pd";}
     	}
      }
      : column {
         key = "params";
         : boxed_column {
            : row {
               : edit_box {
                  label = "Scale";
                  key   = "xs";
               }
               : edit_box {
                  label = "=";
                  key   = "ys";
              }
            }
            : toggle {
               label = "To Fit";
               key   = "fs";
            }
         }
         : boxed_radio_row {
            label = "Rotate";
            : radio_button {label = "0" ; key = "r0";}
            : radio_button {label = "90" ; key = "r90";}
            : radio_button {label = "180" ; key = "r180";}
            : radio_button {label = "270" ; key = "r270";}
         }
         : row {
            : edit_box {label = "Origin X" ; key = "ox";}
            : edit_box {label = "Origin Y" ; key = "oy";}
         }
         : radio_row {
            label = "Plot What?";
            : radio_button {label = "Display" ; key = "d";}
            : radio_button {label = "Extents" ; key = "e";}
            : radio_button {label = "Limits" ; key = "l";}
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
