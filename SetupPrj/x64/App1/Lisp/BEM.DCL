//-------------------------------------------------------------------------//
// Box cutting erase and move command dialogue box.

dcl_settings : default_dcl_settings { audit_level = 0;}

bem : dialog {
   label = "BOX CUTTING ERASE AND MOVE";
   : column
   {
      :boxed_radio_column //	row//	 concatenation
      {
         label = "Command";
         : radio_button
         {
            label    = "Box Cutting Move";
            key      = "bc_m";
            mnemonic = "M";
         }
         : radio_button
         {
            label    = "Box Cutting Erase";
            key      = "bc_e";
            mnemonic = "E";
         }
      }
      : boxed_column
      {
         label = "Select Method";
         : row
         {
            : image_button
            {
               key          = "i_rect";
               color        = graphics_background;
               width        = 13;
               aspect_ratio = 0.73;
               allow_accept = true;
            }
			//spacer_1;
            : image_button
            {
               key          = "i_poly";
               color        = graphics_background;
               width        = 13;
               aspect_ratio = 0.73;
               allow_accept = true;
            }
         }
         : radio_row
         {
            : radio_button
            {
               label    = "Rectangle";
               key      = "r_rect";
               mnemonic = "R";
            }
            : radio_button
            {
               label    = "Polygon";
               key      = "r_poly";
               mnemonic = "P";
            }
         }
      } // end boxed_column
	  : row {
      : column //	concatenation	 row 
      {
         : toggle
         {
            label    = "Except Center Layer";
            key      = "c_lay";
            mnemonic = "C";
         }
         : toggle
         {
            label    = "Select Inside Object";
            key      = "i_obj";
            mnemonic = "I";
         }
      }
	  :boxed_row {
		: toggle {
            label    = "Scale";
            key      = "scale";
		}
		:edit_box {
            key      = "scale1";
			edit_width = 3;
		}
	  }
	  }
   } // end column
   spacer_1;
   ok_cancel;
} // end bem.dcl

//-------------------------------------------------------------------------//

