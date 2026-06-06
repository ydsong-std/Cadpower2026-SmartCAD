 hline : dialog {
      label ="은선 그리기";

          : boxed_column {
            label = "그리기 방법 선택";
              : row {
                 : image_button
                 {
                    key          = "hline1";
                    color        = graphics_background;
                    allow_accept = true;
                    width        = 13;
                    aspect_ratio = 0.75;
                 }
                 : image_button
                 {
                    key          = "hline2";
                    color        = graphics_background;
                    allow_accept = true;
                    width        = 13;
                    aspect_ratio = 0.75;
                 }
                 : image_button
                 {
                    key          = "hline3";
                    color        = graphics_background;
                    allow_accept = true;
                    width        = 13;
                    aspect_ratio = 0.75;
                 }
               }
              : row {
                 : image_button
                 {
                    key          = "hline4";
                    color        = graphics_background;
                    allow_accept = true;
                    width        = 13;
                    aspect_ratio = 0.75;
                 }
                 : image_button
                 {
                    key          = "hline5";
                    color        = graphics_background;
                    allow_accept = true;
                    width        = 13;
                    aspect_ratio = 0.75;
                 }
                 : image_button
                 {
                    key          = "hline6";
                    color        = graphics_background;
                    allow_accept = true;
                    width        = 13;
                    aspect_ratio = 0.75;
                 }
               }
           }
         : row {
             : edit_box {
                label    = "Ltscale : ";
                edi_width = 8;
                mnemonic = "L";
                key      = "ll";
              }
              spacer_1;
             : button {
                label    = "레이어...";
                mnemonic = "S";
                key      = "ss";
              }
              : text {
                 key = "ss_txt";
                 width = 8;
              }
          }
          spacer_1;
         ok_cancel;
      }

