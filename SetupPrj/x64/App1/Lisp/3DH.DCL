//-------------------------------------------------------------------------//
// 3D hatch draw                                                           //

dcl_settings : default_dcl_settings { audit_level = 0;}

ha3 : dialog {
   label = "3D Hatch Draw";
   : column
   {
      : row
      {
         : edit_box
         {
            label = "Scale : ";
            key   = "hsc";
         }
         spacer_1;
         : edit_box
         {
            label = "Angle : ";
            key   = "hag";
         }
      }
      : boxed_row
      {
         label = "Hatch patterns";
         : column
         {
            : radio_button
            {
               label = "Brick";
               key   = "brick";
            }
            : radio_button
            {
               label = "Wood";
               key   = "wood";
            }
            : radio_button
            {
               label = "Paving";
               key   = "paving";
            }
            : radio_button
            {
               label = "Flooring";
               key   = "flooring";
            }
            : radio_button
            {
               label = "Roofing";
               key   = "roofing";
            }
         }
         : column
         {
            : row
            {
               : icon_image { key = "pat0"; }
               : icon_image { key = "pat1"; }
            }
            : row
            {
               : icon_image { key = "pat2"; }
               : icon_image { key = "pat3"; }
            }
            : row
            {
               : icon_image { key = "pat4"; }
               : icon_image { key = "pat5"; }
            }
         }
      }
      : row
      {
         : button
         {
            label    = "Hatch...";
            key      = "3dh_col";
            mnemonic = "C";
         }
         : image_button 
         {
            key         = "3dh_img";
            height      = 1;
            width       = 3;
            fixed_width = true;
            alignment   = left;
         }
         : text 
         {
            key    = "3dh_txt";
            width  = 12;
         }
      }
   }
   spacer_1;
   ok_cancel;
}
