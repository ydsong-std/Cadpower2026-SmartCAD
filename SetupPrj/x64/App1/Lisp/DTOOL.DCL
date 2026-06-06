//-------------------------------------------------------------------------//
// Water, Rib, Line draw tools dialogue box.
// 1993. 11. 24.
//-------------------------------------------------------------------------//

dcl_settings : default_dcl_settings { audit_level = 0;}

dtool : dialog {
   label = "WATER, RIB, LINE DRAW TOOLS";
   : column
   {
      : row
      {
         : image_button
         {
            key          = "0";
            color        = graphics_background;
            allow_accept = true;
            width        = 13;
            aspect_ratio = 0.75;
         }
         : image_button
         {
            key          = "1";
            color        = graphics_background;
            allow_accept = true;
            width        = 13;
            aspect_ratio = 0.75;
         }
         : image_button
         {
            key          = "2";
            color        = graphics_background;
            allow_accept = true;
            width        = 13;
            aspect_ratio = 0.75;
         }
      } // end row
      : row
      {
         : image_button
         {
            key          = "3";
            color        = graphics_background;
            allow_accept = true;
            width        = 13;
            aspect_ratio = 0.75;
         }
         : image_button
         {
            key          = "4";
            color        = graphics_background;
            allow_accept = true;
            width        = 13;
            aspect_ratio = 0.75;
         }
         : image_button
         {
            key          = "5";
            color        = graphics_background;
            allow_accept = true;
            width        = 13;
            aspect_ratio = 0.75;
         }
      } // end row
      : row
      {
         : image_button
         {
            key          = "6";
            color        = graphics_background;
            allow_accept = true;
            width        = 13;
            aspect_ratio = 0.75;
         }
         : image_button
         {
            key          = "7";
            color        = graphics_background;
            allow_accept = true;
            width        = 13;
            aspect_ratio = 0.75;
         }
         : image_button
         {
            key          = "8";
            color        = graphics_background;
            allow_accept = true;
            width        = 13;
            aspect_ratio = 0.75;
         }
      } // end row
//      : row
//      {
//         : button
//         {
//            label = "Layer...";
//            key   = "dtool_lay";
//         }
//         : text
//         {
//            key = "dtool_lay_txt";
//            width = 8;
//        }
//      }
   }
   spacer_1;
   ok_cancel;
} // end dtool.dcl

