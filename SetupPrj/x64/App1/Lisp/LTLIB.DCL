//ltlib.dcl
dcl_settings : default_dcl_settings { audit_level = 0; }
ltlib : dialog  {
     aspect_ratio = 0;
     label = "LEADER TEXT LIBRARY TOOL";
     : row {
         : list_box {
           label = "Leader Text Library";
           key = "fp_list";
           width =  68;
           height = 10;
           allow_accept = true;
		   tabs = "40 45 50";
         }
     }
     :row{
       : column {
         label="Input Text";
         : edit_box{
               key="name_1";
               label="Text(N):";
               allow_accept = true;
               edit_width=50;
               edit_limit=50;
               mnemonic = "N";
         }
        : radio_row {
          :text_part {
                label="Text Justify(J) :";
          }
        : radio_button {
                label      = "Left";
                key        = "left";
                mnemonic = "L";
        }
        : radio_button {
                label      = "Cen";
                key        = "cen";
                mnemonic = "C";
        }
        : radio_button {
                label      = "Mid";
                key        = "mid";
                mnemonic = "M";
        }
        : radio_button {
                label      = "Right";
                key        = "right";
                mnemonic = "R";
        }
        }
         :row{
         : edit_box{
               key="t_h";
               label="Text Height(H):";
               allow_accept = true;
               edit_width=2;
               edit_limit=2;
               mnemonic = "H";
         }
		 :space{
			width = 3;
		 }
         : popup_list{
               key="t_s";
               label="Text Style(S):";
               allow_accept = true;
               edit_width=10;
               edit_limit=10;
               mnemonic = "S";
         }
         }
 		 spacer_1;
      }
      }
       spacer_1;
      :row{
       :column{
         : row {
           : button {
             label = "Append(A)";
             key = "add_data";
             fixed_width     = true;
             width           = 8;
             alignment = centered;
             mnemonic = "A";
           }
           : button {
             label = "Insert(I)";
             key = "ins_data";
             fixed_width     = true;
             width           = 8;
             alignment = centered;
             mnemonic = "I";
           }
           : button {
             label = "Delete(D)" ;
             key   = "rem_data" ;
             fixed_width     = true;
             width           = 8;
             alignment = centered;
             mnemonic = "D";
           }
            : button {
             label = "Run(R)";
             key = "run_data";
             fixed_width     = true;
             width           = 8;
             alignment = centered;
             //is_default       = true;
             mnemonic = "R";
           }
           : button {
             label = " Exit   (E) ";
             key = "cancel";
             fixed_width     = true;
             width           = 8;
             alignment = centered;
             is_cancel       = true;
             mnemonic = "E";
           }
         }
       }
     }
     spacer_1;
}
