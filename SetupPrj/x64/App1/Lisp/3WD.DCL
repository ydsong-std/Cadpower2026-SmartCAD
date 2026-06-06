//-------------------------------------------------------------------------//
// 3D Window Draw                                                          //

dcl_settings : default_dcl_settings { audit_level = 0;}

wd3 : dialog {
   label = "3D Window Draw";
   : row
   {
      : boxed_column
      {
      label = "Window type";
         : row
         {
            : icon_image { key = "3wd0"; }
            : icon_image { key = "3wd1"; }
            : icon_image { key = "3wd2"; }
         }
         : row
         {
            : icon_image { key = "3wd3"; }
            : icon_image { key = "3wd4"; }
            : icon_image { key = "3wd5"; }
         }
         : row
         {
            : icon_image { key = "3wd6"; }
            : icon_image { key = "3wd7"; }
            : icon_image { key = "3wd8"; }
         }
      }
      : column
      {
         : boxed_column
         {
            label = "Input data";
            : edit_box
            {
               label = "Wall    height : ";
               key   = "wal_h";
            }
            : edit_box
            {
               label = "Window  height : ";
               key   = "win_h";
            }
            : edit_box
            {
               label = "Sill    height : ";
               key   = "sil_h";
            }
            : edit_box
            {
               label = "Slide    width : ";
               key   = "sld_w";
            }
            : edit_box
            {
               label = "Project height : ";
               key   = "pro_h";
            }
         }
         : row
         {
            : column
            {
               : button
               {
                  label    = "Wall...";
                  key      = "wal_col";
                  mnemonic = "C";
               }
               : button
               {
                  label    = "Window...";
                  key      = "win_col";
                  mnemonic = "C";
               }
               : button
               {
                  label    = "Frame...";
                  key      = "wfr_col";
                  mnemonic = "C";
               }
            }
            : column
            {
               : image_button 
               {
                  key         = "wal_img";
                  height      = 1;
                  width       = 3;
                  fixed_width = true;
                  alignment   = left;
               }
               : image_button 
               {
                  key         = "win_img";
                  height      = 1;
                  width       = 3;
                  fixed_width = true;
                  alignment   = left;
               }
               : image_button 
               {
                  key         = "wfr_img";
                  height      = 1;
                  width       = 3;
                  fixed_width = true;
                  alignment   = left;
               }
            }
            : column
            {
               : text 
               {
                  key    = "wal_txt";
                  width  = 9;
               }
               : text 
               {
                  key    = "win_txt";
                  width  = 9;
               }
               : text 
               {
                  key    = "wfr_txt";
                  width  = 9;
               }
            }
         }
      }
   }
   spacer_1;
   ok_cancel;
}
