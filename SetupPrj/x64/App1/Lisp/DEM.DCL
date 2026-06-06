// Detail Manager

dcl_settings : default_dcl_settings { audit_level = 0;}

dem : dialog {
   label = "Detail Manager";
   : row
   {
      : column
      {
         : boxed_column
         {
            label = "Type...";
            : radio_button
            {
               label = "General Finish";
               key   = "det1";
               allow_accept = true;
            }
            : radio_button
            {
               label = "Floor & Ceiling";
               key   = "det2";
               allow_accept = true;
            }
            : radio_button
            {
               label = "Wall";
               key   = "det3";
               allow_accept = true;
            }
            : radio_button
            {
               label = "Window";
               key   = "det4";
               allow_accept = true;
            }
            : radio_button
            {
               label = "Stair";
               key   = "det5";
               allow_accept = true;
            }
            : radio_button
            {
               label = "Roof";
               key   = "det6";
               allow_accept = true;
            }
            : radio_button
            {
               label = "Prefabricated";
               key   = "det7";
               allow_accept = true;
            }
            : radio_button
            {
               label = "Micell. Equipment";
               key   = "det8";
               allow_accept = true;
            }
            : radio_button
            {
               label = "Special Work";
               key   = "det9";
               allow_accept = true;
            }
            : radio_button
            {
               label = "Struc. General";
               key   = "det0";
               allow_accept = true;
            }
         }
         : button
         {
            label = "View max";
            key   = "vmax";
         }
      }
      : spacer { width = 0.5;}
      : boxed_column
      {
         label = "Images...";
         : row
         {
            : column
            {
               : image_button
               {
                   key          = "d0";
                   color        = graphics_background;
                   width        = 9;
                   aspect_ratio = 0.75;
                   allow_accept = true;
               }
               : text
               {
                  key = "dt0";
                  alignment = centered;
               }
            }
            : column
            {
               : image_button
               {
                   key          = "d1";
                   color        = graphics_background;
                   width        = 9;
                   aspect_ratio = 0.75;
                   allow_accept = true;
               }
               : text
               {
                  key = "dt1";
                  alignment = centered;
               }
            }
            : column
            {
               : image_button
               {
                   key          = "d2";
                   color        = graphics_background;
                   width        = 9;
                   aspect_ratio = 0.75;
                   allow_accept = true;
               }
               : text
               {
                  key = "dt2";
                  alignment = centered;
               }
            }
            : column
            {
               : image_button
               {
                   key          = "d3";
                   color        = graphics_background;
                   width        = 9;
                   aspect_ratio = 0.75;
                   allow_accept = true;
               }
               : text
               {
                  key = "dt3";
                  alignment = centered;
               }
            }
         }
         : row
         {
            : column
            {
               : image_button
               {
                   key          = "d4";
                   color        = graphics_background;
                   width        = 9;
                   aspect_ratio = 0.75;
                   allow_accept = true;
               }
               : text
               {
                  key = "dt4";
                  alignment = centered;
               }
            }
            : column
            {
               : image_button
               {
                   key          = "d5";
                   color        = graphics_background;
                   width        = 9;
                   aspect_ratio = 0.75;
                   allow_accept = true;
               }
               : text
               {
                  key = "dt5";
                  alignment = centered;
               }
            }
            : column
            {
               : image_button
               {
                   key          = "d6";
                   color        = graphics_background;
                   width        = 9;
                   aspect_ratio = 0.75;
                   allow_accept = true;
               }
               : text
               {
                  key = "dt6";
                  alignment = centered;
               }
            }
            : column
            {
               : image_button
               {
                   key          = "d7";
                   color        = graphics_background;
                   width        = 9;
                   aspect_ratio = 0.75;
                   allow_accept = true;
               }
               : text
               {
                  key = "dt7";
                  alignment = centered;
               }
            }
         }
         : row
         {
            : column
            {
               : image_button
               {
                   key          = "d8";
                   color        = graphics_background;
                   width        = 9;
                   aspect_ratio = 0.75;
                   allow_accept = true;
              }
              : text
              {
                 key = "dt8";
                 alignment = centered;
              }
           }
            : column
            {
               : image_button
               {
                   key          = "d9";
                   color        = graphics_background;
                   width        = 9;
                   aspect_ratio = 0.75;
                   allow_accept = true;
               }
               : text
               {
                  key = "dt9";
                  alignment = centered;
               }
            }
            : column
            {
               : image_button
               {
                   key          = "d10";
                   color        = graphics_background;
                   width        = 9;
                   aspect_ratio = 0.75;
                   allow_accept = true;
               }
               : text
               {
                  key = "dt10";
                  alignment = centered;
               }
            }
            : column
            {
               : image_button
               {
                   key          = "d11";
                   color        = graphics_background;
                   width        = 9;
                   aspect_ratio = 0.75;
                   allow_accept = true;
              }
              : text
              {
                 key = "dt11";
                 alignment = centered;
              }
           }
         }
         : row
         {
            : column
            {
               : image_button
               {
                   key          = "d12";
                   color        = graphics_background;
                   width        = 9;
                   aspect_ratio = 0.75;
                   allow_accept = true;
              }
              : text
              {
                 key = "dt12";
                 alignment = centered;
              }
           }
            : column
            {
               : image_button
               {
                   key          = "d13";
                   color        = graphics_background;
                   width        = 9;
                   aspect_ratio = 0.75;
                   allow_accept = true;
               }
               : text
               {
                  key = "dt13";
                  alignment = centered;
               }
            }
            : column
            {
               : image_button
               {
                   key          = "d14";
                   color        = graphics_background;
                   width        = 9;
                   aspect_ratio = 0.75;
                   allow_accept = true;
               }
               : text
               {
                  key = "dt14";
                  alignment = centered;
               }
            }
            : column
            {
               : image_button
               {
                   key          = "d15";
                   color        = graphics_background;
                   width        = 9;
                   aspect_ratio = 0.75;
                   allow_accept = true;
              }
              : text
              {
                 key = "dt15";
                 alignment = centered;
              }
           }
         }
         : row
         {
            fixed_width = true;
            alignment   = centered;
            : button
            {
               label    = "Previous";
               key      = "p_img";
               width    = 8;
               mnemonic = "P";
               allow_accept = true;
            }
            : spacer {
               width = 2;
            }
            : button
            {
               label    = "Next";
               key      = "n_img";
               width    = 8;
               mnemonic = "N";
               allow_accept = true;
            }
         }
      }
   }
   spacer_1;
   ok_cancel;
}

vmax : dialog {
   label = "View Maximize";
   : boxed_column
   {
      label = "Selected Image...";
      : image
      {
         key          = "vimg";
         color        = graphics_background;
         width        = 60;
         aspect_ratio = 0.75;
      }
   }
   spacer_1;
   : default_button 
   {
      label       = "Minimize...";
      is_cancel   = true;
      alignment   = centered;
      mnemonic    = "C";
      key         = "cancel";
      width       = 8;
      fixed_width = true;
   }
}

