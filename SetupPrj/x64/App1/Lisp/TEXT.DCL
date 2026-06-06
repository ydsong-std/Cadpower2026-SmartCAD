

text_tool : dialog {
  label = "TEXT TOOLS ";
  : row {
      : list_box
      {
         label  = "Justify";
         key    = "justify";
         width  = 20;
      }
      : list_box
      {
         label  = "Style";
         key    = "style";
         width  = 15;
      }
      : column {
         : spacer{ width = 0.5;}
         : row {
           label="Style & Justify";
            : edit_box
            {
               key = "c_st";
               edit_width = 10;
               edit_limit = 31;
            }
            spacer_0;
            : edit_box
            {
               key = "just";
               edit_width = 2;
               edit_limit = 2;
            }
         }
         :boxed_column {
            label = "Text Spec";
            : edit_box
            {
               label = "Height:";
               key   = "txt_ht";
               edit_width = 5;
               edit_limit = 7;
            }
            : edit_box
            {
               label = "Angle :";
               key   = "txt_ang";
               edit_width = 5;
               edit_limit = 7;
            }
            : edit_box
            {
               label = "Space :";
               key   = "txt_spc";
               edit_width = 5;
               edit_limit = 7;
            }
         }
     }
  }
  : row {
        label = "Draw Method";
        : radio_button
        {
           label = "Line Text";
           key   = "l_text";
        }
        : radio_button
        {
           label = "Box Text";
           key   = "b_text";
        }
       : button {
          label = "LAYER";
          key   = "text_layer";
       }
       : text_part{
         key="text_lay_txt";
         width=5;
       }
   }
  spacer_1;
  ok_cancel;
}

