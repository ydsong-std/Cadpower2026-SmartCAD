//-------------------------------------------------------------------------//
// Modify tools dialogue box.
// 1993. 12. 3.

dcl_settings : default_dcl_settings { audit_level = 0;}

motool2 : dialog {
   label = "벽체 편집 도구 2";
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
      : toggle
      {
         label    = "중심선 레이어 제외";
         key      = "cen_lay";
         mnemonic = "C";
      }
   spacer_1;
   ok_cancel;
} // end motool2.dcl
