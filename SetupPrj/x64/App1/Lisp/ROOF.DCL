//-------------------------------------------------------------------------//
// 3D Roof Draw                                                            //

dcl_settings : default_dcl_settings { audit_level = 0;}

roof : dialog {
   label = "3D Roof Draw";
   : column
   {
      : row
      {
         : icon_image { key = "roof0"; }
         : icon_image { key = "roof1"; }
         : icon_image { key = "roof2"; }
      }
      : row
      {
         : icon_image { key = "roof3"; }
         : icon_image { key = "roof4"; }
         : icon_image { key = "roof5"; }
      }
      : row
      {
         : icon_image { key = "roof6"; }
         : icon_image { key = "roof7"; }
         : icon_image { key = "roof8"; }
      }
      : row
      {
         : column
         {
            : edit_box
            {
               label      = "Slope hgt :";
               key        = "slh";
               edit_width = 5;
            }
            : edit_box
            {
               label      = "Wall hgt :";
               key        = "wh";
               edit_width = 5;
            }
         }
         spacer_1;
         : column
         {
            : edit_box
            {
               label      = "Overhang :";
               key        = "ovh";
               edit_width = 5;
            }
            : row
            {
               : button
               {
                  label    = "Roof..";
                  key      = "roof_col";
                  mnemonic = "C";
               }
               : image_button 
               {
                  key         = "roof_img";
                  height      = 1;
                  width       = 3;
                  fixed_width = true;
                  alignment   = left;
               }
               : text 
               {
                  key    = "roof_txt";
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