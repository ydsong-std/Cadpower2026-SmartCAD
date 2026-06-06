add_dcl
: dialog {
   aspect_ratio = 0;
   label = "Add Current Layer";
   : row {
      : boxed_column {
          : edit_box {
             label = "Name      :";
             key   = "add_name";
             edit_width = 15;
             edit_limit = 15;
             fixed_width = true;
          }
          : edit_box {
             label = "Color     :";
             key   = "add_color";
             edit_width = 10;
             edit_limit = 10;
             fixed_width = true;
          }
          : edit_box {
             label = "Line Type :";
             key   = "add_ltype";
             edit_width = 10;
             edit_limit = 10;
             fixed_width = true;
          }
          : edit_box {
             label = "Note      :";
             key   = "add_note";
             edit_width = 32;
             edit_limit = 32;
             fixed_width = true;
          }
      } /* boxed_column */
   } /* row */
   spacer_1;
   ok_cancel;
   errtile;
} /* dialog */

del_dcl
: dialog {
   aspect_ratio = 0;
   label = "Delete Current Layer";
   : row {
      : boxed_column {
          : edit_box {
             label = "Name      :";
             key   = "add_name";
             edit_width = 15;
             edit_limit = 15;
             fixed_width = true;
          }
          : edit_box {
             label = "Color     :";
             key   = "add_color";
             edit_width = 12;
             edit_limit = 12;
             fixed_width = true;
          }
          : edit_box {
             label = "Line Type :";
             key   = "add_ltype";
             edit_width = 12;
             edit_limit = 12;
             fixed_width = true;
          }
          : edit_box {
             label = "Note      :";
             key   = "add_note";
             edit_width = 35;
             edit_limit = 35;
             fixed_width = true;
          }
      } /* boxed_column */
   } /* row */
   spacer_1;
   ok_cancel;
   errtile;
} /* dialog */

