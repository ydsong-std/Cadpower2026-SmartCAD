//-------------------------------------------------------------------------//
// Recover entity tools program dialogue box.
// 1993. 12. 11.

dcl_settings : default_dcl_settings { audit_level = 0;}

rent : dialog {
   label = "RECOVER ENTITY TOOLS";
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
         label    = "Except Center Layer";
         key      = "cen_lay";
         mnemonic = "C";
      }
   } // end column
   spacer_1;
   ok_cancel;
} // end rent.dcl

