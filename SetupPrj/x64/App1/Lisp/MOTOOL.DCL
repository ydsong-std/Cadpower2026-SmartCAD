//-------------------------------------------------------------------------//
// Modify tools dialogue box.
// 1993. 12. 3.

dcl_settings : default_dcl_settings { audit_level = 0;}

motool : dialog {
   label = "MODIFY TOOLS";
   : column
   {
      : row
      {
         : image_button
         {
            key          = "cor";
            color        = graphics_background;
            allow_accept = true;
            width        = 11;
            aspect_ratio = 0.75;
         }
         : image_button
         {
            key          = "bx";
            color        = graphics_background;
            allow_accept = true;
            width        = 11;
            aspect_ratio = 0.75;
         }
         : image_button
         {
            key          = "bx2";
            color        = graphics_background;
            allow_accept = true;
            width        = 11;
            aspect_ratio = 0.75;
         }
      } // end row
      : row
      {
         : image_button
         {
            key          = "int";
            color        = graphics_background;
            allow_accept = true;
            width        = 11;
            aspect_ratio = 0.75;
         }
         : image_button
         {
            key          = "tee";
            color        = graphics_background;
            allow_accept = true;
            width        = 11;
            aspect_ratio = 0.75;
         }
         : image_button
         {
            key          = "opl";
            color        = graphics_background;
            allow_accept = true;
            width        = 11;
            aspect_ratio = 0.75;
         }
      } // end row
      : row
      {
         : image_button
         {
            key          = "fo";
            color        = graphics_background;
            allow_accept = true;
            width        = 11;
            aspect_ratio = 0.75;
         }
         : image_button
         {
            key          = "op";
            color        = graphics_background;
            allow_accept = true;
            width        = 11;
            aspect_ratio = 0.75;
         }
         : image_button
         {
            key          = "wc";
            color        = graphics_background;
            allow_accept = true;
            width        = 11;
            aspect_ratio = 0.75;
         }
      } // end row
      : toggle
      {
         label    = "Except Center Layer";
         key      = "cen_lay";
         mnemonic = "C";
      }
   } // end column
   spacer_1;
   ok_cancel;
} // end motool.dcl
