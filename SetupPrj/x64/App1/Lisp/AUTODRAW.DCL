//-------------------------------------------------------------------------//
// Auto draw function dialogue box.
// 1994. 2. 24.

dcl_settings : default_dcl_settings { audit_level = 0;}

autodraw : dialog {
   label = "AUTOMATIC DRAW TOOLS";
   : row
   {
      : list_box
      {
         label        = "User lists";
         key          = "user_cmd";
         width        = 30;
         allow_accept = true;
         mnemonic     = "U";
      }
      : column
      {
         spacer_1;
         : button
         {
            label    = "  <-- Add   ";
            key      = "add_cmd";
            mnemonic = "A";
         }
         : button
         {
            label    = "   Delete   ";
            key      = "del_cmd";
            mnemonic = "D";
         }
         : button
         {
            label    = "   Open...  ";
            key      = "op_data";
            mnemonic = "O";
         }
         : text { key = "op_name"; }
         : button
         {
            label    = "   Save...  ";
            key      = "sv_data";
            mnemonic = "S";
         }
         : text { key = "sv_name"; }
      } // end column
      : list_box
      {
         label        = "Command lists";
         key          = "cadp_cmd";
         width        = 30;
         mnemonic     = "C";
      }
   } // end row
   spacer_1;
   ok_cancel;
} // end autodraw

//-------------------------------------------------------------------------//

wh_cmd : dialog {
   label = "select next command";
   : row
   {
      : column
      {
         : text { key = "prev_txt"; }
         : button
         {
            label         = "Previous";
            key           = "prev_cmd";
            mnemonic      = "P";
            allow_acccept = true;
         }
      }
      : column
      {
         : text { key = "cur_txt"; }
         : button
         {
            label         = "Current ";
            key           = "cur_cmd";
            mnemonic      = "C";
            allow_acccept = true;
         }
      }
      : column
      {
         : text { key = "next_txt"; }
         : button
         {
            label         = "  Next  ";
            key           = "next_cmd";
            mnemonic      = "N";
            allow_acccept = true;
         }
      }
   } // end row
   spacer_1;
   : button
   {
      label = "Quit";
      key   = "cancel";
      width = 8;
      fixed_width = true;
      alignment = centered;
      is_cancel = true;
      mnemonic = "Q";
   }
} // end wh_cmd

//-------------------------------------------------------------------------//

f_exist : dialog {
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
      : spacer {
         width = 2;
      }
      : default_button
      {
         label = "Cancel";
         key   = "no";
         width = 8;
      }
   }
} // end f_exist

