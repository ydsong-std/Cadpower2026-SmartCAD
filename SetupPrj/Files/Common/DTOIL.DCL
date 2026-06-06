//-------------------------------------------------------------------------//
// Urinal, Washbowl, Cubicle draw program dialogue box.
// 1993. 12. 1.
//-------------------------------------------------------------------------//

dcl_settings : default_dcl_settings { audit_level = 0;}

dtoil : dialog {
   label = "변기, 세면대 그리기";
   : row
   {
      : column
      {
         : text {
            label = "";
         }
         : row
         {
            : image_button
            {
               key          = "toil_img";
               color        = graphics_background;
               width        = 17;
               allow_accept = true;
               aspect_ratio = 0.75;
               fixed_width  = true;
            }
            : column
            {
               : radio_button
               {
                  label    = "세면기";
                  key      = "washbowl";
                  mnemonic = "W";
               }
               : radio_button
               {
                  label    = "소변기";
                  key      = "urinal";
                  mnemonic = "U";
               }
               : radio_button
               {
                  label    = "큐비클";
                  key      = "cubicle";
                  mnemonic = "C";
               }
            } // end column
         } // end row

      } // end column
      : column
      {
         : boxed_column
         {
            label = "칸막이 설정";
            key = "cu_box";
            : edit_box
            {
               label    = "두께 : ";
               key      = "p_thk";
               mnemonic = "T";
            }
            : row
            {
               : radio_button
               {
                  label    = "없음";
                  key      = "non";
                  mnemonic = "N";
               }
               : radio_button
               {
                  label    = "시작";
                  key      = "one";
                  mnemonic = "1";
               }
               : radio_button
               {
                  label    = "끝";
                  key      = "two";
                  mnemonic = "2";
               }
               : radio_button
               {
                  label    = "모두";
                  key      = "all";
                  mnemonic = "A";
               }
            } // end row
         } // end boxed_column
         : row
         {
            : button
            {
               label = "레이어...";
               key   = "dtoil_lay";
            }
            : text
            {
               key = "dtoil_lay_txt";
               width = 8;
            }
         }
         : button
         {
            label = "심볼 유형 선택...";
            key   = "s_style";
         }
      } // end column
   } // end row
   spacer_1;
   ok_cancel;
} // end dtoil.dcl

s_style : dialog {
   label = "심볼 유형 선택";
   : row
   {
      : boxed_row
      {
         label = "단순 평면";
         : column
         {
            : image_button
            {
               key          = "s0";
               color        = graphics_background;
               width        = 10;
               allow_accept = true;
               aspect_ratio = 0.75;
               fixed_width  = true;
            }
            : image_button
            {
               key          = "s1";
               color        = graphics_background;
               width        = 10;
               allow_accept = true;
               aspect_ratio = 0.75;
               fixed_width  = true;
            }
            : image_button
            {
               key          = "s2";
               color        = graphics_background;
               width        = 10;
               allow_accept = true;
               aspect_ratio = 0.75;
               fixed_width  = true;
            }
         } // end column
         : column
         {
            : image_button
            {
               key          = "s3";
               color        = graphics_background;
               width        = 10;
               allow_accept = true;
               aspect_ratio = 0.75;
               fixed_width  = true;
            }
            : image_button
            {
               key          = "s4";
               color        = graphics_background;
               width        = 10;
               allow_accept = true;
               aspect_ratio = 0.75;
               fixed_width  = true;
            }
            : image_button
            {
               key          = "s5";
               color        = graphics_background;
               width        = 10;
               allow_accept = true;
               aspect_ratio = 0.75;
               fixed_width  = true;
            }
         } // end column
      } // end boxed_row
      : boxed_row
      {
         label = "상세 평면";
         : column
         {
            : image_button
            {
               key          = "d0";
               color        = graphics_background;
               width        = 10;
               allow_accept = true;
               aspect_ratio = 0.75;
               fixed_width  = true;
            }
            : image_button
            {
               key          = "d1";
               color        = graphics_background;
               width        = 10;
               allow_accept = true;
               aspect_ratio = 0.75;
               fixed_width  = true;
            }
            : image_button
            {
               key          = "d2";
               color        = graphics_background;
               width        = 10;
               allow_accept = true;
               aspect_ratio = 0.75;
               fixed_width  = true;
            }
         } // end column
         : column
         {
            : image_button
            {
               key          = "d3";
               color        = graphics_background;
               width        = 10;
               allow_accept = true;
               aspect_ratio = 0.75;
               fixed_width  = true;
            }
            : image_button
            {
               key          = "d4";
               color        = graphics_background;
               width        = 10;
               allow_accept = true;
               aspect_ratio = 0.75;
               fixed_width  = true;
            }
            : image_button
            {
               key          = "d5";
               color        = graphics_background;
               width        = 10;
               allow_accept = true;
               aspect_ratio = 0.75;
               fixed_width  = true;
            }
         } // end column
      } // end boxed_row
      : boxed_column
      {
         label = "입면";
         : image_button
         {
            key          = "e0";
            color        = graphics_background;
            width        = 10;
            allow_accept = true;
            aspect_ratio = 0.75;
            fixed_width  = true;
         }
         : image_button
         {
            key          = "e1";
            color        = graphics_background;
            width        = 10;
            allow_accept = true;
            aspect_ratio = 0.75;
            fixed_width  = true;
         }
         : image_button
         {
            key          = "e2";
            color        = graphics_background;
            width        = 10;
            allow_accept = true;
            aspect_ratio = 0.75;
            fixed_width  = true;
         }
      } // end boxed_column
   } // end row
   spacer_1;
   ok_cancel;
} // end s_style

