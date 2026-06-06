//
//    DDBUB.DCL
//
//    (C) Copyright 1993 by ATCL CO.
//
//

dcl_settings : default_dcl_settings { audit_level = 1; }

ddbub: dialog {
 aspect_ratio = 0;
 label = "BUBBLE DRAW";
  :row{
   :boxed_column {
	  label = "Bubble";
	  : edit_box {
            label = "Bubble Diameter:";
            mnemonic   = "B";
            key        = "b_Dia";
            edit_width = 4;
            edit_limit = 4;
      }
      : row {
       : text_part {
            label = " Color :";
       }
       : image_button {
            key   = "b_Color";
            height = 1;
            width = 3;
            fixed_width = true;
       }
       : text_part {
            key = "b_ColorEdit";
            width  = 7;
            fixed_width = true;
       }
      }
      : edit_box {
            label      = "Bubble Length:";
            mnemonic   = "L";
            key        = "b_Tie";
            edit_width = 4;
            edit_limit = 4;
      }
      
   }
   :boxed_column {
      label = "Text";
	  width = 23;
	  : edit_box {
            label      = "Text Height:";
            mnemonic   = "T";
            key        = "b_TextH";
            edit_width = 4;
            edit_limit = 4;
      }
      : row{
		   : text_part {
				label = " Color :";
		   }
			: image_button {
				key   = "b_TextColor";
				height = 1;
				width = 3;
				fixed_width = true;
			}
			: text_part {
				key  = "b_TextEdit";
				width  = 7;
				fixed_width = true;
			}
      }
      : popup_list {
            label        ="Text Type :";
            mnemonic     = "x";
            key          = "b_TextType";
            list         = "X1 X2\nY1 Y2\n1 2 3\nA B C\n";
            popup_height = 4;
			width        = 5;
     }
     
   }

  }
  :row {
	 : button {
        label      = "Point Select Draw";
        mnemonic   = "P";
        key        = "b_pdraw";
      }
	  :spacer {
		width = 5;
	  }
	 : button {
        label= "Windows Select Draw";
        key="b_wdraw";
     }
  }
  spacer_1;
  ok_cancel;
  errtile;
}
