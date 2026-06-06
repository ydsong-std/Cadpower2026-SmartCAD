//-------------------------------------------------------------------------//
// Walking Through                                                         //

dcl_settings : default_dcl_settings { audit_level = 0;}

ani : dialog {
   label = "Walking Through";
   : column
   {
      : edit_box
      {
         label = "Base file name for .scr / .sld  : ";
         key   = "baname";
      }
      : edit_box
      {
         label = "Delay time of animation  (sec)  : ";
         key   = "dtime";
      }
      : edit_box
      {
         label = "Number of frames    (over 3EA)  : ";
         key   = "np";
      }
      : row
      {
         : boxed_column
         {
            label = "Display type";
            : radio_button
            {
               label = "Hide";
               key   = "hi";
            }
            : radio_button
            {
               label = "Shade";
               key   = "sd";
            }
            : radio_button
            {
               label = "Wireframe";
               key   = "wi";
            }
         }
         : boxed_column
         {
            label = "Camera option";
            : edit_box
            {
               label = "Lense size  (mm) : ";
               key   = "lense";
            }
            : edit_box
            {
               label = "1st cam location : ";
               key   = "iz";
            }
            : edit_box
            {
               label = "2nd cam location : ";
               key   = "fz";
            }
         }
      }
   }
   spacer_1;
   ok_cancel;
} // end ani.dcl

ani_exist : dialog {
   label = "Warning";
   : paragraph
   {
      : text_part
      {
         label = "That script file already exists in this directory.";
      }
      : text_part
      {
         label = "Do you want to replace it with the new script ?";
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
} // end ani_exist