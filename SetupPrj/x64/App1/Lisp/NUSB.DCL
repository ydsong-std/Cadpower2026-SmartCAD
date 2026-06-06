//-------------------------------------------------------------------------//
//                      User Make Block Dialogue Box                       //
//                                                                         //
//                            File   : usb.dcl                           //
//                            Date   : 1993.10.7                           //
//                            Author : Kim Y S                             //
//                                                                         //
//-------------------------------------------------------------------------//

dcl_settings : default_dcl_settings { audit_level = 0;}

usb1 : dialog {
   label        = "USER LIBRARY BLOCK";
   :row{
         : boxed_column
         {
           label = "Block List";
               : list_box
               {
                  width = 8;
                  key = "list_files";
                  allow_accept = false;
               }
               : button
               {
                     label    = "Delete Block";
                     key      = "del_blk";
                     mnemonic = "D";
               }
               :row
               {
                 : toggle
                 {
                             label    = "Oops";
                             key      = "ops";
                             mnemonic = "O";
                 }
                 : toggle
                 {
                             label    = "Replace";
                             key      = "rep";
                             mnemonic = "R";
                 }
               }
               : edit_box
               {
                        label        = "Name:";
                        key          = "w_name";
                        edit_width   = 8;
                        edit_limit   = 8;
               }
               : button
               {
                        label    = "Make Block";
                        key      = "make_blk";
                        mnemonic = "M";
               }
//               :row
//               {
                 : button
                 {
                       label      = "Insert Block";
                       key        = "ins_blk";
                       mnemonic   = "I";
                 }
//                 : edit_box
//                 {
//                       label        = ":";
//                       key          = "b_name";
//                      edit_width   = 8;
//                 }
//               }
               : edit_box
               {
                  label        = "Scale:";
                  key          = "sc_fac";
                  mnemonic   = "S";
                  edit_width   = 8;
               }
               : edit_box
               {
                  label        = "roTate:";
                  key          = "r_ang";
                  mnemonic   = "T";
                  edit_width   = 8;
               }
               :row{
                  : toggle
                  {
                        label    = "mUlti";
                        key      = "m_ins";
                        mnemonic = "U";
                  }
                  : toggle
                  {
                       label    = "Redef";
                        key      = "rede_fine";
                        mnemonic = "f";
                  }
               }
               : text {
                 key = "error";
                 label = " ";
               }
         }
         : boxed_column
         {
         label = "Display User Library Block";
            : row {
               : image_button {
                 color = 0;
                 width = 12;
                 aspect_ratio = 0.75;
                 key = "pica";
               }
               : image_button {
                 color = 0;
                 width = 12;
                 aspect_ratio = 0.75;
                 key = "picb";
               }
               : image_button {
                 color = 0;
                 width = 12;
                 aspect_ratio = 0.75;
                 key = "picc";
               }
               : image_button {
                 color = 0;
                 width = 12;
                 aspect_ratio = 0.75;
                 key = "picd";
               }
            }
            : row {
                 : image_button {
                   color = 0;
                   width = 12;
                   aspect_ratio = 0.75;
                   key = "pice";
                 }
                 : image_button {
                   color = 0;
                   width = 12;
                   aspect_ratio = 0.75;
                   key = "picf";
                 }
                 : image_button {
                     color = 0;
                     width = 12;
                     aspect_ratio = 0.75;
                     key = "picg";
                 }
               : image_button {
                 color = 0;
                 width = 12;
                 aspect_ratio = 0.75;
                 key = "pich";
               }
            }
            : row {
                 : image_button {
                     color = 0;
                     width = 12;
                     aspect_ratio = 0.75;
                     key = "pici";
                 }
                 : image_button {
                     color = 0;
                     width = 12;
                     aspect_ratio = 0.75;
                     key = "picj";
                 }
                 : image_button {
                     color = 0;
                     width = 12;
                     aspect_ratio = 0.75;
                     key = "pick";
                 }
               : image_button {
                 color = 0;
                 width = 12;
                 aspect_ratio = 0.75;
                 key = "picl";
               }
            }
            : row {
                 : image_button {
                     color = 0;
                     width = 12;
                     aspect_ratio = 0.75;
                     key = "picm";
                 }
                 : image_button {
                     color = 0;
                     width = 12;
                     aspect_ratio = 0.75;
                     key = "picn";
                 }
                 : image_button {
                     color = 0;
                     width = 12;
                     aspect_ratio = 0.75;
                     key = "pico";
                 }
               : image_button {
                 color = 0;
                 width = 12;
                 aspect_ratio = 0.75;
                 key = "picp";
               }
             }
             : text {
                 key = "dfilnavn";
                 label = "File: ";
             }
             : row {
                : button {
                    key = "vmnyprev";
                    label = "Prev_Page";
                    mnemonic = "P";
                    fixed_width = true;
                }
                : button {
                    key = "vmnynext";
                    label = "Next_Page";
                    mnemonic = "N";
                    fixed_width = true;
                }
                : text {
                    key = "pagecount";
                    label = "  Page: [1] of [1]";
                    width = 20;
                }
                : button
                {
                    label       = "Exit";
                    key         = "cancel";
                    mnemonic    = "E";
                    is_cancel   = true;
                }
             }
         }
  }
}
