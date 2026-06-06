//
//    AUTODIM.DCL
//
//    (C) Copyright 1993 by GUNCAD CO.
//
//    By James
//    1993/9/7
//
//   Description
//
//   For using autodim.lsp
//   autodim.dcl is called by autodim.lsp
//
//   REVISION
//
//

//dcl_settings : default_dcl_settings { audit_level = 3; }

autodim
: dialog {
   aspect_ratio = 0;
   label = "AUTO DIMENSION";
   :toggle {
    label = "Dimemsion Draw On/Off";
    key = "dim_of";
   }
   : boxed_column {
      //label = "Dimension      Center Line Distance       Sum     Bub & Text";
      : row {
         : text {
           label = "Dimension";
           width = 10;
         }
		 : text {
           label = "Center Line Spaces";
           width = 32;
         }
         : text {
            label = "Sum";
            width = 4;
         }
         : text {
            label = "Bub";
            width = 5;
         }
         : text {
            label = "Text";
            width = 6;
         }
      }
   	  : row {
         : toggle {
           label = "Upper";
           mnemonic = "U";
           key = "udim";
		   width = 10;
         }
         : edit_box {
            key = "udist";
            edit_width = 30;
            edit_limit = 120;
            fixed_width = true;
         }
         : text_part {
            key = "usum";
            width = 6;
         }
         : toggle {
            key = "ububble";
         }
         : popup_list {
            key = "utext";
            list  = "X1 X2\nY1 Y2\n1 2 3\nA B C\n";
            popup_height = 4;
         }
      }
      : row {
         : toggle {
            label    = "Left ";
            mnemonic = "L";
            key      = "ldim";
			width = 10;
         }
         : edit_box {
            key = "ldist";
            edit_width = 30;
            edit_limit = 120;
            fixed_width = true;
         }
         : text_part {
            key = "lsum";
            width = 6;
         }
         : toggle {
            key = "lbubble";
         }
         : popup_list {
            key = "ltext";
            list  = "X1 X2\nY1 Y2\n1 2 3\nA B C\n";
            popup_height = 4;
         }
      }
      : row {
         : toggle {
            label    = "Right";
            mnemonic = "R";
            key      = "rdim";
			width = 10;
         }
         : edit_box {
            key = "rdist";
            edit_width = 30;
            edit_limit = 120;
            fixed_width = true;
         }
         : text_part {
            key = "rsum";
            width = 6;
         }
         : toggle {
            key = "rbubble";
         }
         : popup_list {
            key = "rtext";
            list  = "X1 X2\nY1 Y2\n1 2 3\nA B C\n";
            popup_height = 4;
         }
      }
      : row {
         : toggle {
            label    = "Lower";
            mnemonic = "o";
            key      = "lwdim";
			width = 10;
         }
         : edit_box {
            key = "lwdist";
            edit_width = 30;
            edit_limit = 120;
            fixed_width = true;
         }
         : text_part {
            key = "lwsum";
            width = 6;
         }
         : toggle {
            key = "lwbubble";
         }
         : popup_list {
            key = "lwtext";
            list  = "X1 X2\nY1 Y2\n1 2 3\nA B C\n";
            popup_height = 4;
         }
      }
   }
   : row {
      : boxed_column {
        label = "Dim Feature";
      : image {
         key = "dim_img";
         width = 15;
         aspect_ratio = 0.75;
         color = 0;
      }
      : button {
        label="Dim Manager";
        mnemonic = "D";
        key="dim_m";
      }
      }
      : column {
         : row {
            : boxed_column {
               label = "Dim & Center Line";
               width = 30;
               : toggle {
                  label    = "Comma(,)";
                  mnemonic = "C";
                  key      = "comma";
               }
               
               : popup_list {
                  label        = "Center Line Type:";
                  mnemonic     = "T";
                  key          = "gtype";
                  list         = "Office\nHouse\n";
                  popup_height = 2;
				  edit_width   = 10;
               }
               : row {
                  : button {
                     label       = "Layer";
                     mnemonic    = "a";
                     key         = "dlayer";
                     width  = 5;
                     fixed_width = true;
                  }
				  :text_part{
                    key="dlayer_t";
                    width =5;
                  }
                  : image_button {
                     key   = "dcolor_b";
                     width = 3;
                     aspect_ratio = 1;
                     fixed_width = true;
                  }
                  :text_part{
                    key="dcolor_bt";
                    width =7;
                  }
				  
               }

			   : row {
                  : button {
                     label      = "Layer";
                     mnemonic   = "y";
                     key        = "clayer";
                     width = 5;
                     fixed_width = true;
                  }
                  :text_part{
                    key="clayer_t";
                    width =5;
                  }
                  : image_button {
                     key   = "ccolor_b";
                     width = 3;
                     aspect_ratio = 1;
                     fixed_width = true;
                  }
                  :text_part{
                    key="ccolor_bt";
                    width =7;
                  }
               }
            }
            : boxed_column {
               label = "Bubble";
			   :toggle{
                    label="All Hor";
                    key="all_h";
               }
			   //: text_part {
               //   label = "  ---   Bubble   ---";
               //}
               : edit_box {
                  label       = "Bubble's Dia:";
                  mnemonic    = "i";
                  key         = "bdia";
                  edit_width  = 4;
                  edit_limit  = 4;
				  width  = 22;
                  fixed_width = true;
               }
               : row {
                  : image_button {
                     key   = "bcolor_b";
                     width = 3;
                     aspect_ratio = 1;
                     fixed_width = true;
                  }
                  : text_part {
                     key   = "bcolor";
                     width=18;
                     fixed_width = true;
                  }
               }
               //: text_part {
               //   label = "  ---   Text in Bubble   ---";
               //}
               : edit_box {
                  label       = "Text's Height   :";
                  mnemonic    = "H";
                  key         = "texth";
                  edit_width  = 4;
                  edit_limit  = 4;
				  width  = 22;
                  fixed_width = true;
               }
               : row {
                  : image_button {
                     key   = "textc_b";
                     width = 3;
                     aspect_ratio = 1;
                     fixed_width = true;
                  }
                  : text_part {
                     key   = "textc";
                     width=18;
                     fixed_width = true;
                  }
                  
               }
            }
         }
      }
   }
   spacer_1;
   ok_cancel;
   errtile;
}

