//-------------------------------------------------------------------------//
//

dcl_settings : default_dcl_settings { audit_level = 0;}

wo : dialog {
   label = "WALL OPEN TRIM";
   : column
   {
    : row {
          : boxed_column {
          label = "Current Options"; 
 	  : image {
               key          = "img";
               color        = graphics_background;
               allow_accept = true;
               width        = 5;
               height       = 5;
               aspect_ratio = 1.2;
               }
          }
	  spacer;
	  : column {
	  : edit_box
	  {
            label        = "Openning size";
	    key          = "o_wid";
	    edit_width   = 8;
	   }
          spacer;
         : row { 
         : radio_column {
            fixed_width = true;
            : radio_button {
                    fixed_width = true;
                    label = "Auto Pick  ";
                    key = "autopick";
                    mnemonic = "P";
                    }
            spacer;
            : radio_button {
                    fixed_width = true;
                    label = "Base Point";
                    key = "basepoint";
                    mnemonic = "B";
                    }
            }
            : column {
                : edit_box {
                    fixed_width = true;
                    key = "autopick_dist";
                    edit_width = 8;
                    edit_limit = 8;
                }
            }
          }
          : toggle{
                 label    = "Sill Lines";
                 key      = "sill";
                 mnemonic = "S";
                 }
	  }
    }
      : boxed_column
      {
      label = "Wall Openning Method";
         : row
         {
            : image_button
            {
               key          = "img1";
               color        = graphics_background;
               allow_accept = true;
               width        = 7;
               aspect_ratio = 0.75;
            }
            : image_button
            {
               key          = "img2";
               color        = graphics_background;
               allow_accept = true;
               width        = 7;
               aspect_ratio = 0.75;
            }
            : image_button
            {
               key          = "img3";
               color        = graphics_background;
               allow_accept = true;
               width        = 7;
               aspect_ratio = 0.75;
            }
            : image_button
            {
               key          = "img4";
               color        = graphics_background;
               allow_accept = true;
               width        = 7;
               aspect_ratio = 0.75;
            }
         }
      } // end boxed_column
      spacer_1;
      : row
      {
         fixed_width = true;
         alignment   = centered;
         : default_button
         {
            label        = "Apply";
            key          = "accept";
            width        = 8;
            mnemonic     = "A";
            allow_accept = true;
            is_default   = true;
         }
         : spacer {
            width = 2;
         }
         : button
         {
            label     = "Exit";
            key       = "cancel";
            width     = 8;
            mnemonic  = "E";
            is_cancel = true;
         }
      } // end row
   } // end column
} // end wo.dcl


