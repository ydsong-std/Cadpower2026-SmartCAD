//-------------------------------------------------------------------------//
// Box cutting erase and move command dialogue box.

dcl_settings : default_dcl_settings { audit_level = 0;}

bem : dialog {
   label = "다각형 내부 이동 및 지우기";
   : column
   {
      :boxed_radio_column //	row//	 concatenation
      {
         label = "실행 명령";
         : radio_button
         {
            label    = "다각형 내부 이동";
            key      = "bc_m";
            mnemonic = "M";
         }
         : radio_button
         {
            label    = "다각형 내부 지우기";
            key      = "bc_e";
            mnemonic = "E";
         }
      }
      : boxed_column
      {
         label = "선택 방법";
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
               label    = "사각형";
               key      = "r_rect";
               mnemonic = "R";
            }
            : radio_button
            {
               label    = "다각형";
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
            label    = "중심선 도면층 제외";
            key      = "c_lay";
            mnemonic = "C";
         }
         : toggle
         {
            label    = "내부 도면요소 선택";
            key      = "i_obj";
            mnemonic = "I";
         }
      }
	  :boxed_row {
		: toggle {
            label    = "축척";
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
