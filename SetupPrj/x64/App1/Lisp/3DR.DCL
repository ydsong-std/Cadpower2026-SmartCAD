//-------------------------------------------------------------------------//
// 3D Door Draw                                                            //

dcl_settings : default_dcl_settings { audit_level = 0;}

dr3 : dialog {
   label = "3D Door Draw";
   : column
   {
      : boxed_column
      {
         label = "Door type";
         : row
         {
            : image
            {
               key          = "c_dr";
               color        = graphics_background;
               allow_accept = true;
               width        = 20;
               aspect_ratio = 0.7;
            }
            : image
            {
               key          = "c_hd";
               color        = graphics_background;
               allow_accept = true;
               width        = 20;
               aspect_ratio = 0.7;
            }
         }
         : button
         {
            label = "Set door type";
            key   = "s_dr";
         }
      }
      : row
      {
         : edit_box
         {
            label = "Wall Hgt : ";
            key   = "w_hgt";
         }
         spacer_1;
         : edit_box
         {
            label = "Door Hgt : ";
            key   = "d_hgt";
         }
      }
      : boxed_column
      {
         label = "Color";
         : row
         {
            : row
            {
               : button
               {
                  label    = "Wall...";
                  key      = "wal_col";
                  mnemonic = "C";
               }
               : image_button 
               {
                  key         = "wal_img";
                  height      = 1;
                  width       = 3;
                  fixed_width = true;
                  alignment   = left;
               }
               : text 
               {
                  key    = "wal_txt";
                  width  = 9;
               }
            }
            : row
            {
               : button
               {
                  label    = "Door...";
                  key      = "3dr_col";
                  mnemonic = "C";
               }
               : image_button 
               {
                  key         = "3dr_img";
                  height      = 1;
                  width       = 3;
                  fixed_width = true;
                  alignment   = left;
               }
               : text 
               {
                  key    = "3dr_txt";
                  width  = 9;
               }
            }
         }
         : row
         {
            : row
            {
               : button
               {
                  label    = "Frame..";
                  key      = "dfr_col";
                  mnemonic = "C";
               }
               : image_button 
               {
                  key         = "dfr_img";
                  height      = 1;
                  width       = 3;
                  fixed_width = true;
                  alignment   = left;
               }
               : text 
               {
                  key    = "dfr_txt";
                  width  = 9;
               }
            }
            : row
            {
               : button
               {
                  label    = "Handle.";
                  key      = "dhd_col";
                  mnemonic = "C";
               }
               : image_button 
               {
                  key         = "dhd_img";
                  height      = 1;
                  width       = 3;
                  fixed_width = true;
                  alignment   = left;
               }
               : text 
               {
                  key    = "dhd_txt";
                  width  = 9;
               }
            }
         }
      }
   }
   spacer_1;
   ok_cancel;
}

dty : dialog {
   label = "3D Door Type";
   : row
   {
      : boxed_row
      {
         label = "Door Elevation type";
         : column
         {
            : icon_image { key = "3dr0"; }
            : icon_image { key = "3dr1"; }
            : icon_image { key = "3dr2"; }
            : icon_image { key = "3dr3"; }
         }
         : column
         {
            : icon_image { key = "3dr4"; }
            : icon_image { key = "3dr5"; }
            : icon_image { key = "3dr6"; }
            : icon_image { key = "3dr7"; }
         }
         : column
         {
            : icon_image { key = "3dr8"; }
            : icon_image { key = "3dr9"; }
            : icon_image { key = "3dr10"; }
            : icon_image { key = "3dr11"; }
         }
      }
      : boxed_row
      {
         label = "Door Handle type";
         : column
         {
            : icon_image { key = "3dh0"; }
            : icon_image { key = "3dh1"; }
            : icon_image { key = "3dh2"; }
            : icon_image { key = "3dh3"; }
         }
         : column
         {
            : icon_image { key = "3dh4"; }
            : icon_image { key = "3dh5"; }
            : icon_image { key = "3dh6"; }
            : icon_image { key = "3dh7"; }
         }
      }
   }
   spacer_1;
   ok_cancel;
}