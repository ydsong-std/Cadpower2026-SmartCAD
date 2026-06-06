//-------------------------------------------------------------------------//
//                      Text Library for English version                   //

dcl_settings : default_dcl_settings { audit_level = 0;}

tle : dialog {
   label        = "문자 라이브러리";
   : column
   {
      : row
      {
         : image_button
         {
            key          = "0";
            color        = graphics_background;
            allow_accept = true;
            width        = 7;
            aspect_ratio = 0.8;
         }
         : image_button
         {
            key          = "1";
            color        = graphics_background;
            allow_accept = true;
            width        = 7;
            aspect_ratio = 0.8;
         }
         : image_button
         {
            key          = "2";
            color        = graphics_background;
            allow_accept = true;
            width        = 7;
            aspect_ratio = 0.8;
         }
         : image_button
         {
            key          = "3";
            color        = graphics_background;
            allow_accept = true;
            width        = 7;
            aspect_ratio = 0.8;
         }
         : image_button
         {
            key          = "4";
            color        = graphics_background;
            allow_accept = true;
            width        = 7;
            aspect_ratio = 0.8;
         }
      }
      : row
      {
         : image_button
         {
            key          = "5";
            color        = graphics_background;
            allow_accept = true;
            width        = 7;
            aspect_ratio = 0.8;
         }
         : image_button
         {
            key          = "6";
            color        = graphics_background;
            allow_accept = true;
            width        = 7;
            aspect_ratio = 0.8;
         }
         : image_button
         {
            key          = "7";
            color        = graphics_background;
            allow_accept = true;
            width        = 7;
            aspect_ratio = 0.8;
         }
         : image_button
         {
            key          = "8";
            color        = graphics_background;
            allow_accept = true;
            width        = 7;
            aspect_ratio = 0.8;
         }
         : image_button
         {
            key          = "9";
            color        = graphics_background;
            allow_accept = true;
            width        = 7;
            aspect_ratio = 0.8;
         }
      }
      : row
      {
         : image_button
         {
            key          = "10";
            color        = graphics_background;
            allow_accept = true;
            width        = 7;
            aspect_ratio = 0.8;
         }
         : image_button
         {
            key          = "11";
            color        = graphics_background;
            allow_accept = true;
            width        = 7;
            aspect_ratio = 0.8;
         }
         : image_button
         {
            key          = "12";
            color        = graphics_background;
            allow_accept = true;
            width        = 7;
            aspect_ratio = 0.8;
         }
         : image_button
         {
            key          = "13";
            color        = graphics_background;
            allow_accept = true;
            width        = 7;
            aspect_ratio = 0.8;
         }
         : image_button
         {
            key          = "14";
            color        = graphics_background;
            allow_accept = true;
            width        = 7;
            aspect_ratio = 0.8;
         }
      }
      : row
      {
         : image_button
         {
            key          = "15";
            color        = graphics_background;
            allow_accept = true;
            width        = 7;
            aspect_ratio = 0.8;
         }
         : image_button
         {
            key          = "16";
            color        = graphics_background;
            allow_accept = true;
            width        = 7;
            aspect_ratio = 0.8;
         }
         : image_button
         {
            key          = "17";
            color        = graphics_background;
            allow_accept = true;
            width        = 7;
            aspect_ratio = 0.8;
         }
         : image_button
         {
            key          = "18";
            color        = graphics_background;
            allow_accept = true;
            width        = 7;
            aspect_ratio = 0.8;
         }
         : image_button
         {
            key          = "19";
            color        = graphics_background;
            allow_accept = true;
            width        = 7;
            aspect_ratio = 0.8;
         }
      }
      : row
      {
         : image_button
         {
            key          = "20";
            color        = graphics_background;
            allow_accept = true;
            width        = 7;
            aspect_ratio = 0.8;
         }
         : image_button
         {
            key          = "21";
            color        = graphics_background;
            allow_accept = true;
            width        = 7;
            aspect_ratio = 0.8;
         }
         : image_button
         {
            key          = "22";
            color        = graphics_background;
            allow_accept = true;
            width        = 7;
            aspect_ratio = 0.8;
         }
         : image_button
         {
            key          = "23";
            color        = graphics_background;
            allow_accept = true;
            width        = 7;
            aspect_ratio = 0.8;
         }
         : image_button
         {
            key          = "24";
            color        = graphics_background;
            allow_accept = true;
            width        = 7;
            aspect_ratio = 0.8;
         }
      }
      : row
      {
         : radio_button
         {
            label = "페이지 1";
            key   = "page1";
         }
         : radio_button
         {
            label = "페이지 2";
            key   = "page2";
         }
         : radio_button
         {
            label = "페이지 3";
            key   = "page3";
         }
         : radio_button
         {
            label = "페이지 4";
            key   = "page4";
         }
         : radio_button
         {
            label = "페이지 5";
            key   = "page5";
         }
      }
      : spacer { height = 0.5;}
      : row
      {
         : column
         {
            : edit_box
            {
               label = "문자 높이 : ";
               key   = "thg";
               edit_width = 8;
            }
            : popup_list
            {
               label = "문자 정렬";
               key   = "tjus";
            }
            : popup_list
            {
               label = "문자 스타일";
               key   = "tsty";
            }
         }
         : column
         {
           :row{
            : toggle
            {
               label = "박스 그리기";
               key   = "bdraw";
            }
            :toggle{
               label="박스 크기";
               key="fixb";
               width           = 8;
            }
           }
            : boxed_column
            {
               key = "bdraw_ct";
               : edit_box
               {
                  label = "박스 높이 : ";
                  key   = "bhg";
               }
               : edit_box
               {
                  label = "박스 너비 : ";
                  key   = "bwd";
               }
            }
         }
      }
   }
   spacer_1;
   : row
   {
      : button
      {
         label = "추가";
         key   = "tadd";
      }
      : button
      {
         label = "삭제";
         key   = "tdel";
      }
      : button
      {
         label      = "실행";
         key        = "accept";
         is_default = true;
      }
      : button
      {
         label     = "끝내기";
         key       = "cancel";
         is_cancel = true;
      }
   }
}
