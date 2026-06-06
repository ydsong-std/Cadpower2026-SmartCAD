//tlib.dcl
dcl_settings : default_dcl_settings { audit_level = 0; }
tlib : dialog  {
     aspect_ratio = 0;
     label = "TEXT LIBRARY TOOL";
     : row {
         : list_box {
           label = "Text Library";
           key = "fp_list";
           width =  47;
           height = 10;
           allow_accept = true;
		   tabs = "30 33 36";
         }
     }
     :row{
       : column {
         label="Input Text";
         : edit_box{
               key="name_1";
               label="Text(N):";
               allow_accept = true;
               edit_width=30;
	       edit_limit=30;
               mnemonic = "N";
         }
            : radio_row {
		:text_part {
                   label=" Text Justify(J) :";
		}
                : radio_button {
                    label      = "Left";
                    key        = "left";
                    mnemonic = "F";
                }
                : radio_button {
                    label      = "Cen";
                    key        = "cen";
                    mnemonic = "F";
                }
                : radio_button {
                    label      = "Mid";
                    key        = "mid";
                    mnemonic = "F";
                }
                : radio_button {
                    label      = "Right";
                    key        = "right";
                    mnemonic = "F";
                }
            }

         :row{
         : edit_box{
               key="t_h";
               label="Text Height(H):";
               allow_accept = true;
               edit_width=5;
               edit_limit=5;
               mnemonic = "H";
			   width=25;
         }
         : popup_list{
               key="t_s";
               label="Text Style(S):";
               allow_accept = true;
               edit_width=10;
               edit_limit=10;
               mnemonic = "S";
			   width=25;
         }
         }
         :row{
         : edit_box{
               key="bt_h";
               label="Text Box Height(B):";
               allow_accept = true;
               edit_width=5;
               edit_limit=5;
               mnemonic = "B";
			   width=25;
         }
         : edit_box{
               key="bt_w";
               label="Text Box Width(W):";
               allow_accept = true;
               edit_width=5;
               edit_limit=5;
               mnemonic = "W";
			   width=25;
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
         }
         :row {
          :toggle{
           label="Box Draw";
           key="btd";
           width           = 8;
          }
          :toggle{
           label="Fixed Box Size";
           key="fixb";
           width           = 8;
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