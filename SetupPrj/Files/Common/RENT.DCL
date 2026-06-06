//-------------------------------------------------------------------------//
// Recover entity tools program dialogue box.
// 1993. 12. 11.

dcl_settings : default_dcl_settings { audit_level = 0;}

rent : dialog {
   label = "선 및 원 복구 도구";
   : column
   {
      : row
      {
         : image_button
         {
            key          = "rci";
            color        = graphics_background;
            width        = 13;
            aspect_ratio = 0.75;
         }
         : image_button
         {
            key          = "lj";
            color        = graphics_background;
            width        = 13;
            aspect_ratio = 0.75;
         }
         : image_button
         {
            key          = "rli";
            color        = graphics_background;
            width        = 13;
            aspect_ratio = 0.75;
         }
      } // end row
      : toggle
      {
         label    = "중심선 레이어 제외";
         key      = "cen_lay";
         mnemonic = "C";
      }
   } // end column
   spacer_1;
   ok_cancel;
} // end rent.dcl

