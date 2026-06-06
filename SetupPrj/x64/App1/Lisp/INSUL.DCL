//-------------------------------------------------------------------------//
// Insulation and open mark draw dialogue box
// 1993. 11. 20.
//-------------------------------------------------------------------------//

dcl_settings : default_dcl_settings { audit_level = 0;}

insul : dialog {
   label = "INSULATION, OPEN MARK DRAW";
   : column
   {
      : row
      {
         : image_button
         {
            key          = "ins0";
            color        = graphics_background;
            allow_accept = true;
            width        = 13;
            aspect_ratio = 0.75;
         }
         : image_button
         {
            key          = "ins1";
            color        = graphics_background;
            allow_accept = true;
            width        = 13;
            aspect_ratio = 0.75;
         }
         : image_button
         {
            key          = "ins2";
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
            key          = "ins3";
            color        = graphics_background;
            allow_accept = true;
            width        = 13;
            aspect_ratio = 0.75;
         }
         : image_button
         {
            key          = "ins4";
            color        = graphics_background;
            allow_accept = true;
            width        = 13;
            aspect_ratio = 0.75;
         }
         : image_button
         {
            key          = "ins5";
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
            key          = "ins6";
            color        = graphics_background;
            allow_accept = true;
            width        = 13;
            aspect_ratio = 0.75;
         }
         : image_button
         {
            key          = "ins7";
            color        = graphics_background;
            allow_accept = true;
            width        = 13;
            aspect_ratio = 0.75;
         }
         : image_button
         {
            key          = "ins8";
            color        = graphics_background;
            allow_accept = true;
            width        = 13;
            aspect_ratio = 0.75;
         }
      } // end row
      : row
      {
         : toggle
         {
            label = "Explode Insert";
            key   = "exp_ins";
            mnemonic = "E";
         }
         : button
         {
            label = "Layer...";
            key   = "insul_lay";
         }
         : text
         {
            key = "insul_lay_txt";
            width = 8;
         }
      }
   } // end column
   spacer_1;
   ok_cancel;
}

//-------------------------------------------------------------------------//
