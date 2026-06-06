
//
//    DIM_MNG.DCL
//
//    (C) Copyright 1993 by GUNCAD CO.
//
//    By James
//    1993/8/25
//
//   Description
//
//
//   REVISION
//
//

dcl_settings : default_dcl_settings { audit_level = 0; }

dim_mng
: dialog {
   aspect_ratio = 0;
   label = "DIMENSION MANAGER";
   : row {
      : boxed_column {
         label = "Arrow";
         : radio_row {
//         : row {
            label = "Type";
            :radio_button{
               label    = "Arrow";
               mnemonic = "A";
               key      = "arrow";
            }
            :radio_button{
               label    = "Tick";
               mnemonic = "T";
               key      = "tick";
            }
            :radio_button{
               label    = "Dot";
               mnemonic = "D";
               key      = "dot";
            }
            :radio_button{
               label    = "User";
               mnemonic = "U";
               key      = "user";
            }
         }
         spacer;
         : row {
            : column {
               : edit_box {
                  label       = "Size";
                  mnemonic    = "S";
                  key         = "size";
                  edit_width  = 5;
                  edit_limit  = 5;
                  fixed_width = ture;
               }
               : edit_box {
                  label       = "Tick Ext.";
                  mnemonic    = "e";
                  key         = "tick_ext";
                  edit_width  = 5;
                  edit_limit  = 5;
                  fixed_width = ture;
               }
               : row {
                  : button {
                     label       = "File";
                     mnemonic    = "F";
                     key         = "file";
                     width       = 4;
//                   fixed_width = true;
                  }
                  : edit_box {
                     label = "";
                     key   = "block";
//                     edit_width = 11;
//                     edit_limit = 11;
//                     fixed_width = ture;
                  }
               }
            }
            : image {
               label = "";
               key   = "arrow_img";
               width = 10;
               aspect_ratio = 0.8;
               fixed_height = true;
               fixed_width = true;
               color = black;
            }
         }
      }
      : column {
         label = "Draw Extension Line";
         : row {
            : radio_column {
               : edit_box {
                 label       = "Dimexo :";
                 mnemonic    = "x";
                 key         = "dimexo";
                 edit_width  = 4;
                 edit_limit  = 4;
                 fixed_width = ture;
               }
               : edit_box {
                 label       = "Dimexe :";
                 mnemonic    = "e";
                 key         = "dimexe";
                 edit_width  = 4;
                 edit_limit  = 4;
                 fixed_width = ture;
               }
               : edit_box {
                 label       = "Dimdle :";
                 mnemonic    = "l";
                 key         = "dimdle";
                 edit_width  = 4;
                 edit_limit  = 4;
                 fixed_width = ture;
               }
               : edit_box {
                 label       = "Dimdli :";
                 mnemonic    = "m";
                 key         = "dimdli";
                 edit_width  = 4;
                 edit_limit  = 4;
                 fixed_width = ture;
               }
            }
            : image {
               label = "";
               key   = "ext_img";
               width = 13;
               aspect_ratio = 0.8;
               fixed_height = true;
               fixed_width = true;
               color = black;
            }
         }
            : popup_list {
                label       = "Visibility :";
                mnemonic    = "V";
                key         = "bfsn";
                edit_width  = 10;
                fixed_width = ture;
            }
      }
   }
   spacer_1;
   : row {  /* Second ROW */
      : row {
         label = "Color";
         : column {
            : row {
               : image_button {
                  key   = "dimclrd";
                  width = 3;
                  aspect_ratio=1;
                  fixed_width = ture;
                  color = black;
               }
               : text_part {
                  key   = "dim_color";
                  width = 10;
                  fixed_width = ture;
               }
            }
            : row {
               : image_button {
                  key   = "dimclre";
                  width = 3;
                  aspect_ratio=1;
                  fixed_width = ture;
                  color = black;
               }
               : text_part {
                  key   = "ext_color";
                  width = 10;
                  fixed_width = ture;
               }
            }
            : row {
               : image_button {
                  key   = "dimclrt";
                  width = 3;
                  aspect_ratio=1;
                  fixed_width = ture;
                  color = black;
               }
               : text_part {
                  key   = "txt_color";
                  width=10;
                  fixed_width = ture;
               }
            }
         }
         : image {
            key   = "color_img";
            width = 10;
            aspect_ratio = 0.8;
            fixed_width = true;
            fixed_height=true;
            color = black;
         }
      }
      : boxed_column {
         label = "Dimension Text";
         : toggle {
            label    = "Text Comma Input";
            key      = "comma";
            mnemonic = "C";
         }
         : edit_box {
            label       = "Height:";
            mnemonic    = "H";
            key         = "height";
            edit_width  = 10;
            edit_limit  = 10;
            fixed_width = ture;
         }
         : popup_list {
            label       = "Style:";
            mnemonic    = "y";
            key         = "style";
            edit_width  = 10;
            fixed_width = ture;
         }
      }
      :boxed_column{
            : edit_box {
               label = "Dim Scale:";
               key   = "dimscale";
               mnemonic = "S";
               edit_width = 5;
               fixed_width = ture;
            }
            : button {
               label    = "Save File";
               mnemonic = "S";
               key      = "save";
            }
            : button {
               label    = "Read File";
               mnemonic = "R";
               key      = "read";
            }
      }
   }
   spacer_1;
   ok_cancel;
   errtile;
}

