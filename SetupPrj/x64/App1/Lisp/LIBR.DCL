//-------------------------------------------------------------------------//
//                        Library Block Dialogue Box                       //
//                                                                         //
//                            File   : usb.dcl                           //
//                            Date   : 1995. 2.20                          //
//                            Author : Kim Y S                             //
//                                                                         //
//-------------------------------------------------------------------------//

dcl_settings : default_dcl_settings { audit_level = 0;}

libr : dialog {
   label        = "BLOCK LIBRARY SELECT";
   : row
   {
      : boxed_column
      {
         label = "Mode Select";
         : popup_list {
            key = "mode_sel";
            mnemonic = "M";
            height = 2;
            width = 15;
         }
         : text
         {
            key = "libr_tit";
            label = "   ";
            width = 15;
         }
         : list_box
         {
            width = 16;
            key = "list_files";
            height = 21;
            mnemonic = "F";
            allow_accept = false;
//            is_cancel   = true;
          }
//         spacer_1;
      }
      : boxed_column
      {
         label = "Block Library Display";
            : row {
               : image_button {
                 color = 0;
                 width = 12;
                 aspect_ratio = 0.6;
                 key = "pica";
               }
               : image_button {
                 color = 0;
                 width = 12;
                 aspect_ratio = 0.6;
                 key = "picb";
               }
               : image_button {
                 color = 0;
                 width = 12;
                 aspect_ratio = 0.6;
                 key = "picc";
               }
               : image_button {
                 color = 0;
                 width = 12;
                 aspect_ratio = 0.6;
                 key = "picd";
               }
            }
            : row {
                 : image_button {
                   color = 0;
                   width = 12;
                   aspect_ratio = 0.6;
                   key = "pice";
                 }
                 : image_button {
                   color = 0;
                   width = 12;
                   aspect_ratio = 0.6;
                   key = "picf";
                 }
                 : image_button {
                     color = 0;
                     width = 12;
                     aspect_ratio = 0.6;
                     key = "picg";
                 }
               : image_button {
                 color = 0;
                 width = 12;
                 aspect_ratio = 0.6;
                 key = "pich";
               }
            }
            : row {
                 : image_button {
                     color = 0;
                     width = 12;
                 aspect_ratio = 0.6;
                     key = "pici";
                 }
                 : image_button {
                     color = 0;
                     width = 12;  //14
                 aspect_ratio = 0.6;
                     key = "picj";
                 }
                 : image_button {
                     color = 0;
                     width = 12;
                 aspect_ratio = 0.6;
                     key = "pick";
                 }
               : image_button {
                 color = 0;
                 width = 12;
                 aspect_ratio = 0.6;
                 key = "picl";
               }
            }
            : row {
                 : image_button {
                     color = 0;
                     width = 12;
                 aspect_ratio = 0.6;
                     key = "picm";
                 }
                 : image_button {
                     color = 0;
                     width = 12;
                 aspect_ratio = 0.6;
                     key = "picn";
                 }
                 : image_button {
                     color = 0;
                     width = 12;
                 aspect_ratio = 0.6;
                     key = "pico";
                 }
               : image_button {
                 color = 0;
                 width = 12;
                 aspect_ratio = 0.6;
                 key = "picp";
               }
             }
             : text {
                 key = "dfilnavn";
                 label = "File: ";
                 width = 45;
             }
             : row {
                : toggle{
                  label = "Option MSG";
                  key = "msgonoff";
                }
                : button {
                    key = "vmnyprev";
                    label = "PREV PAGE";
                    mnemonic = "P";
                    fixed_width = true;
                }
                : button {
                    key = "vmnynext";
                    label = "NEXT PAGE";
                    mnemonic = "N";
                    fixed_width = true;
                }
                : text {
                    key = "pagecount";
                    label = "  Page: [1] of [1]";
                    width = 20;
                }
            }
//            spacer_1;
            : row
            {
               : button
               {
                  label       = "Simple";
                  key         = "simple";
                  width       = 8;
                  mnemonic    = "S";
//                  is_cancel   = true;
               }
               : button
               {
                  label       = "detail";
                  key         = "detail";
                  width       = 8;
                  mnemonic    = "D";
//                  is_cancel   = true;
               }
               : button
               {
                  label       = " 3  D ";
                  key         = "treeD";
                  width       = 8;
                  mnemonic    = "D";
//                  is_cancel   = true;
               }
               : button
               {
                    label       = "Exit";
                    key         = "exit";
                    width       = 8;
                    mnemonic    = "E";
                    is_cancel   = true;
               }
             }
      }
   }
}

set_ltype : dialog {
    label = "SELECT LINETYPE";
    image_block;
    : list_box {
        key = "list_lt";
        allow_accept = true;
        width = 30;
    }
    : edit_box {
        key = "edit_lt";
        allow_accept = false;
        label = "Linetype : ";
        edit_limit = 31;
        mnemonic = "L";
    }
    spacer_1;
    ok_cancel;
}
