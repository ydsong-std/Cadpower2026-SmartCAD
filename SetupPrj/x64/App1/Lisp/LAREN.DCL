//-------------------------------------------------------------------------//
// Layer make and rename program dialogue box.
// 1994. 2. 16.
//-------------------------------------------------------------------------//

dcl_settings : default_dcl_settings { audit_level = 0;}

laren : dialog {
   label = "LAYER RENAME TOOLS";
   : column
   {
      : list_box
      {
         label           = "Old name    |New name    |Color   |Linetype     ";
         key             = "l_list";
         width           = 43;
      }
      : row
      {
         : boxed_row
         {
         label = "Selected layer";
            : column
            {
               : text {
                  label = " Old layer name :";
               }
               : spacer { height = 0.4; }
               : text {
                  label = " New layer name :";
               }
               : spacer { height = 0.4; }
               : row
               {
                  : button
                  {
                     label    = "Color...";
                     key      = "l_col";
                     mnemonic = "C";
                  }
                  : image_button 
                  {
                     key         = "co_img";
                     height      = 1;
                     width       = 3;
                     fixed_width = true;
                     alignment   = left;
                  }
               }
               : button 
               {
                  label    = "Ltype...";
                  key      = "l_lty";
                  mnemonic = "L";
               }
            }
            : column
            {
               : text
               {
                   key    = "o_nme";
                   width  = 12;
               }
               : edit_box 
               {
                   key         = "n_nme";
                   edit_width  = 12;
                   edit_limit  = 12;
                   fixed_width = true;
                   alignment   = right;
               }
               : text 
               {
                   key    = "co_txt";
                   width  = 12;
               }
               : text 
               {
                   key    = "lt_txt";
                   width  = 12;
               }
            } // end column
         } // end boxed_row
         : column
         {
           : spacer { height = 0.5;}
           : button 
           {
               label    = "Open...";
               key      = "get_fl";
               mnemonic = "O";
           }
           : text { key = "fl_txt";}
           : button 
           {
               label    = "Save";
               key      = "sv_lay";
               mnemonic = "S";
           }
           : text { key = "sv_txt";}
           : button 
           {
               label    = "Rename";
               key      = "ren_lay";
               mnemonic = "R";
           }
         } // end column
      } // end row
   } // end column
   spacer_1;
   : row
   {
   alignment = centered;
   fixed_width = true;
      : button
      {
         label       = "Exit";
         key         = "cancel";
         width       = 8;
         mnemonic    = "E";
         is_cancel   = true;
      }
   }
} // end laren.dcl

//-------------------------------------------------------------------------//

lay_lty : dialog {
   label = "Linetype select";
   : column
   {
      : list_box
      {
         label        = "Linetype list";
         width        = 15;
         height       = 12;
         key          = "lty_list";
         allow_accept = true;
      }
      : edit_box
      {
         label        = "Name : ";
         key          = "lty_name";
         edit_width   = 10;
         allow_accept = true;
      }
   }
   spacer_1;
   ok_cancel;
} // end lay_lty

//-------------------------------------------------------------------------//

fn_exist : dialog {
   label = "Warning";
   : paragraph
   {
      : text_part
      {
         label = "That block file already exists in this directory.";
      }
      : text_part
      {
         label = "Do you want to replace it with the new block?";
      }
   }
   spacer_1;
   : row
   {
      fixed_width = true;
      alignment   = centered;
      : button
      {
         label    = "Replace";
         Mnemonic = "R";
         key      = "yes";
         width    = 8;
      }
      : spacer { width = 2; }
      : default_button
      {
         label = "Cancel";
         key   = "no";
         width = 8;
      }
   }
} // end fn_exist
