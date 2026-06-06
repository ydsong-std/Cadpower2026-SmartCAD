//-------------------------------------------------------------------------//
// Elevator draw program dialogue box.
// 1993. 11. 26.
//-------------------------------------------------------------------------//

dcl_settings : default_dcl_settings { audit_level = 0;}

ele : dialog {
   label = "엘리베이터 그리기";
			   width    = 15;
               fixed_width  = true;
   : row
   {
      : boxed_column
      {
      label = "방법";
         : row
         {
		    :concatenation{
            : image_button
            {
               key          = "s_img";
               color        = graphics_background;
               allow_accept = true;
               width        = 15;
               aspect_ratio = 0.75;
            }
            : image_button
            {
               key          = "d_img";
               color        = graphics_background;
               allow_accept = true;
               width        = 15;
               aspect_ratio = 0.75;
            }
			}
         }
         : row
         {
		    :concatenation{
            : radio_button
            {
               label    = "간단히 그리기   ";
               key      = "simple";
               mnemonic = "S";
			   width    = 18;
            }
            : radio_button
            {
               label    = "자세히 그리기";
               key      = "detail";
               mnemonic = "D";
			   //width    = 16;
            }
			}
         }
         : row
         {
		    :concatenation{
            : radio_button
            {
               label    = "직접 그리기   ";
               key      = "dr_cmd";
               mnemonic = "C";
			   width    = 18;
            }
            : radio_button
            {
               label    = "블럭 삽입";
               key      = "bl_ins";
               mnemonic = "B";
			   //width    = 16;
            }
			}
         }
		
         : row
         {
		    :concatenation{
            : radio_button
            {
               label    = "일반형";
               key      = "stand";
               mnemonic = "T";
			   width    = 18;
            }
            : radio_button
            {
               label    = "운구형";
               key      = "trunk";
               mnemonic = "r";
			   //width    = 16;
            }
			}
         }
         : row
         {
		    :concatenation{
            : radio_button
            {
               label    = "일반형 틀";
               key      = "st_frame";
               mnemonic = "F";
			   width    = 18;
            }
            : radio_button
            {
               label    = "고급형 틀";
               key      = "de_frame";
               mnemonic = "e";
			   //width    = 16;
            }
			}
         }
      } // end boxed_column
      : boxed_column
      {
        label = "크기";
 		width = 35;
		fixed_width=true;
		 : text {
            label = "인원      A  X  B           입구            W  X  D ";
			tabs = "4 8 10 12 16 23 27 29";
         }
         : popup_list
         {
            key        = "si_lst";
            edit_width = 32;
			tabs = "4 8 10 12 16 23 27 29";
				fixed_width=true;
         }
		 : row
		 {
			width = 35;
			fixed_width=true;
			: button
            {
               label    = "생성";
               key      = "create";
               mnemonic = "C";
 			   width = 5;
			   fixed_width=true;
            }
			: button
            {
               label    = "수정";
               key      = "modify";
               mnemonic = "M";
 			   width = 5;
			   fixed_width=true;
           }
			: button
            {
               label    = "삭제";
               key      = "delete";
               mnemonic = "D";
 			   width = 5;
			   fixed_width=true;
            }
		 }
         : row
         {
            : column
            {
            key = "car_edit";
               : text {
                  label = "    크기";
               }
			   width = 18;
			   fixed_width=true;
               : edit_box
               {
                  label      = "너비(A):";
                  mnemonic   = "W";
                  key        = "car_wid";
                  edit_width = 5;
				width = 15;
				//fixed_width=true;
               }
               : edit_box
               {
                  label      = "깊이(B):";
                  mnemonic   = "B";
                  key        = "car_dep";
                  edit_width = 5;
				width = 15;
				//fixed_width=true;
               }
            }
            : column
            {
               key   = "trunk_edit";
               : text {
                  label = "   운구형 크기";
               }
   			   width = 18;
			   fixed_width=true;
            : edit_box
               {
                  label      = "너비(W):";
                  mnemonic   = "i";
                  key        = "trunk_wid";
                  edit_width = 5;
				width = 15;
				//fixed_width=true;
               }
               : edit_box
               {
                  label      = "깊이(H):";
                  mnemonic   = "H";
                  key        = "trunk_dep";
                  edit_width = 5;
				width = 15;
				//fixed_width=true;
               }
            }
         } // end row
		 : edit_box
		 {
			label      = "입구 크기(ENT):";
			key        = "ent_wid";
			mnemonic   = "N";
			edit_width = 5;
			width = 33;
			fixed_width=true;
		 }
		 : edit_box
		 {
			label      = "인원 :";
			key        = "man";
			mnemonic   = "A";
			edit_width = 5;
			width = 33;
			fixed_width=true;
		 }
         : row
         {
		    :concatenation{
            : button
            {
               label = "레이어...";
               key   = "ele_lay";
            }
            : text
            {
               key = "ele_lay_txt";
               width = 6;
            }
		//	}
		//	:concatenation{
            : image_button {
                key    = "ele_image";
                width  = 3;
                aspect_ratio = 1;
            }
            : text {
                key   = "ele_text";
                width = 9;
            }
			}
         }
      }
   } // end column
   spacer_1;
   ok_cancel;
} // end ele.dcl


// DOS
ele1 : dialog {
   label = "ELEVATOR DRAW";
   : row
   {
      : boxed_column
      {
      label = "Draw Method";
         : row
         {
            : image_button
            {
               key          = "s_img";
               color        = graphics_background;
               allow_accept = true;
               width        = 15;
               aspect_ratio = 0.75;
               fixed_width  = true;
            }
            : image_button
            {
               key          = "d_img";
               color        = graphics_background;
               allow_accept = true;
               width        = 15;
               aspect_ratio = 0.75;
               fixed_width  = true;
            }
         }
         : row
         {
            : radio_button
            {
               label    = "Simple Draw   ";
               key      = "simple";
               mnemonic = "S";
            }
            : radio_button
            {
               label    = "Detail Draw";
               key      = "detail";
               mnemonic = "D";
            }
         }
         : row
         {
            : radio_button
            {
               label    = "Draw Command   ";
               key      = "dr_cmd";
               mnemonic = "C";
            }
            : radio_button
            {
               label    = "Block Insert";
               key      = "bl_ins";
               mnemonic = "B";
            }
         }
         : row
         {
            : radio_button
            {
               label    = "Standard Type";
               key      = "stand";
               mnemonic = "T";
            }
            : radio_button
            {
               label    = "Trunk type";
               key      = "trunk";
               mnemonic = "r";
            }
         }
         : row
         {
            : radio_button
            {
               label    = "Standard Frame";
               key      = "st_frame";
               mnemonic = "F";
            }
            : radio_button
            {
               label    = "Delux Frame";
               key      = "de_frame";
               mnemonic = "e";
            }
         }
      } // end boxed_column
      : boxed_column
      {
      label = "Elevator Size";
         : text {
            label = "MAN   A  X  B     ENT   W  X  D ";
         }
         : popup_list
         {
            key        = "si_lst";
            edit_width = 35;
         }
         : row
         {
            : column
            {
            key = "car_edit";
               : text {
                  label = "    Car Size";
               }
               : edit_box
               {
                  label      = "Width(A):";
                  mnemonic   = "W";
                  key        = "car_wid";
                  edit_width = 5;
               }
               : edit_box
               {
                  label      = "Depth(B):";
                  mnemonic   = "B";
                  key        = "car_dep";
                  edit_width = 5;
               }
            }
            : column
            {
               key   = "trunk_edit";
               : text {
                  label = "   Trunk Size";
               }
               : edit_box
               {
                  label      = "Width(W):";
                  mnemonic   = "i";
                  key        = "trunk_wid";
                  edit_width = 5;
               }
               : edit_box
               {
                  label      = "Depth(H):";
                  mnemonic   = "H";
                  key        = "trunk_dep";
                  edit_width = 5;
               }
            }
         } // end row
         : edit_box
         {
            label      = "Entrance Width  ( ent )     :";
            key        = "ent_wid";
            mnemonic   = "N";
            edit_width = 5;
         }
         : row
         {
            : button
            {
               label = "Layer...";
               key   = "ele_lay";
            }
            : text
            {
               key = "ele_lay_txt";
               width = 8;
            }
            : image_button {
                key    = "ele_image";
                width  = 3;
                fixed_width = true;
                aspect_ratio = 1;
            }
            : text {
                key   = "ele_text";
                width = 10;
            }
         }
      }
   } // end column
   spacer_1;
   ok_cancel;
} // end ele.dcl

