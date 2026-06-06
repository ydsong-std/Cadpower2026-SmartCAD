//-------------------------------------------------------------------------//
// Variable style box draw program dialogue box.
// 1993. 11. 17.

dcl_settings : default_dcl_settings { audit_level = 0;}

dbox : dialog {
   label = "박스 그리기";
   : column
   {
      : boxed_row
      {
      label = "형태 선택";
         :column
         {
            : image_button
            {
               key          = "normal";
               color        = graphics_background;
               allow_accept = true;
               width        = 12;
               aspect_ratio = 0.7;
            }
            :text
            {
               label     = "보통";
               alignment = centered;
            }
         }
         :column
         {
            : image_button
            {
               key          = "double";
               color        = graphics_background;
               allow_accept = true;
               width        = 12;
               aspect_ratio = 0.7;
            }
            : text
            {
               label     = "겹친박스";
               alignment = centered;
            }
         }
         : column
         {
            : image_button
            {
               key          = "triangle";
               color        = graphics_background;
               allow_accept = true;
               width        = 12;
               aspect_ratio = 0.7;
            }
            : text
            {
               label     = "삼각";
               alignment = centered;
            }
         }
      } // end boxed_row
      : boxed_radio_row
      {
         label = "방법";
         : column
         {
            : radio_button
            {
               label    = "길이 & 폭";
               key      = "leng";
               mnemonic = "L";
            }
            : radio_button
            {
               label    = "두개의 모서리선택";
               key      = "corner";
               mnemonic = "T";
            }
            : radio_button
            {
               label    = "입방체";
               key      = "cubic";
               mnemonic = "C";
            }
         }
         : column
         {
            : radio_button
            {
               label    = "폴리라인";
               key      = "pl_draw";
               mnemonic = "P";
            }
            : radio_button
            {
               label    = "라인";
               key      = "l_draw";
               mnemonic = "L";
            }
            : radio_button
            {
               label    = "솔리드";
               key      = "s_draw";
               mnemonic = "S";
            }
         }
      } // end boxed_radio_row
      : boxed_radio_row
      {
         label = "내측라인";
         mnemonic = "I";
         key   = "inside";
         : radio_button
         {
            label    = "없음";
            key      = "none";
            mnemonic = "N";
         }
         : radio_button
         {
            label    = "/ 라인";
            key      = "one";
            mnemonic = "/";
         }
         : radio_button
         {
            label    = "X축 라인";
            key      = "two";
            mnemonic = "X";
         }
      }
      : row
      {
         : toggle
         {
            label    = "회전 각도";
            key      = "ro_ang";
            mnemonic = "R";
         }
         : button
         {
            label = "레이어...";
            key   = "dbox_lay";
            mnemonic = "a";
         }
         : text
         {
            key = "lay_txt";
            width = 8;
         }
      }
      spacer_1;
      ok_cancel;
   } // end column
} // end dbox.dcl


