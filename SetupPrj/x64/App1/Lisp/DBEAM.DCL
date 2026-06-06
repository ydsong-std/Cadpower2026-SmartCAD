dbeam : dialog {
   label = "BEAM & STEEL BAR DRAW";
   : column {
         : row {
            : image_button
            {
               key          = "dbeam1";
               color        = graphics_background;
               allow_accept = true;
               width        = 20;
               aspect_ratio = 0.75;
            }
            : image_button
            {
               key          = "dbeam2";
               color        = graphics_background;
               allow_accept = true;
               width        = 20;
               aspect_ratio = 0.75;
            }
          }
         : row {
            : image_button
            {
               key          = "dbeam3";
               color        = graphics_background;
               allow_accept = true;
               width        = 20;
               aspect_ratio = 0.75;
            }
            : image_button
            {
               key          = "dbeam4";
               color        = graphics_background;
               allow_accept = true;
               width        = 20;
               aspect_ratio = 0.75;
            }
          }
         : row
         {
            : button
            {
               label = "Layer...";
               key   = "dbeam_lay";
            }
            : text
            {
               key = "dbeam_lay_txt";
               width = 8;
            }
         }
   }
   spacer_1;
   ok_cancel;
}
