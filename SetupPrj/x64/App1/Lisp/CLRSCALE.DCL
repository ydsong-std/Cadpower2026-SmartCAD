a1 : dialog
    {
      width = 40;
      height = 10;
      fixed_height = true;
      fixed_width = true;
      key = "`a1a1";
      : column
      {
      : row
      {
      : column
      {
      : button
      {
        label = "Change Scale...";
        key = "`a1a2";
        action = "(`aa3)";
      }
      }
      : column
      {
      : button
      {
        label = "Set Scale...";
        key = "`a1a3";
        action = "(`aa2)";
      }
      }
      }
      }
      : column
      {
      : row
      {
      : column
      {
      : paragraph
      {
        width = 15;
        fixed_width = true;
      : text_part
      {
        label = "Enter Distance";
      }
      : text_part
      {
        label = "or height:";
      }
      }
      }
      : column
      {
      spacer_0;
      : edit_box
      {
        key = "`a1a4";
        edit_width = 8;
        edit_limit = 30;
      }
      }
      : column
      {
      : text_part
      {
       label = "or";
      }
      }
      : column
      {
      spacer_0;
      : button
      {
        label = "Pick <";
        key = "`a1a5";
        width = 6;
        fixed_width = true;
        action = "(`aa8)";
        alignment = right;
      }
      }
      }
      : row
      {
      : column
      {
      : paragraph
      {
        width = 15;
        fixed_width = true;
      : text_part
      {
        label = "";
      }
      : text_part
      {
        label = "Enter angle:";
      }
      }
      }
      : column
      {      
      spacer_0;
      : edit_box
      {
        key = "`a1a6";
        edit_width = 8;
        edit_limit = 30;
      }
      }
      : column
      {
      : text_part
      {
        label = "or";
      }
      }
      : column
      {
      spacer_0;
      : button
      {
        label = "Pick <";
        key = "`a1a7";
        width = 6;
        fixed_width = true;
        action = "(`aa9)";
        alignment = right;
      }
      }
      }
      }
      spacer_0;
      : row
      {
      : button
      {
        label = "OK";
        action = "(`aa17)";
        key = "`a1a8";
        width = 10;
        fixed_width = true;
        allow_accept = true;
        is_default = true;
      }
      : button
      {
        label = "Cancel";
        action = "(done_dialog 0)";
        key = "`a1a9";
        width = 10;
        fixed_width = true;
        is_cancel = true;
      }
     : button
      {
        label = "HELP...";
        key = "`a3a7";
        width = 10;
        fixed_width = true;
        action = "(`aa4 1 2)";
      }
      }
    }
a2 : dialog
   {
      width = 40;
      height = 10;
      fixed_height = true;
      fixed_width = true;
      key = "`a2a1";
      spacer_1;
      : column
      {
      : row
      {
      : column
      {
      : paragraph
      {
       width = 17;
       fixed_width = true;
      : text_part
      {
        label = "Current Sheet ";
      }
      : text_part
      {
        label = "Scale Factor:";
      }
      }
      }
      : column
      {
      spacer_0;
      : edit_box
      {
        key = "`a2a2";
        edit_width = 6;
        edit_limit = 30;
      }
      }
      : column
      {
      : text_part
      {
        label = "or";
      }
      }
      : column
      {
      spacer_0;
      : button
      {
        label = "Figure...";
        key = "`a2a3";
        fixed_width = true;
        action = "(`aa10)";
        alignment = right;
      }
      }
      }
      : row
      {
      spacer_1;
      spacer_1;
      }
      : row
      {
      : column
      {
      : paragraph
      {
        width = 17;
        fixed_width = true;
      : text_part
      {
        label = "Current Detail ";
      }
      : text_part
      {
        label = "Scale Factor:";
      }
      }
      }
      : column
      {
      spacer_0;
      : edit_box
      {
        key = "`a2a4";
        edit_width = 6;
        edit_limit = 30;
      }
      }
      : column
      {
      : text_part
      {
       label = "or";
      }
      }
      : column
      {
      spacer_0;
      : button
      {
        label = "Figure...";
        key = "`a2a5";
        fixed_width = true;
        action = "(`aa11)";
        alignment = right;
      }
      }
      }
      : row
      {
      spacer_1;
      }
      }
      : row
      {
      : button
      {
        label = "OK";
        action = "(`aa16)";
        key = "`a2a6";
        width = 10;
        fixed_width = true;
        allow_accept = true;
      }
      : button
      {
        label = "Cancel";
        is_default = true;
        action = "(done_dialog)";
        key = "`a2a7";
        width = 10;
        fixed_width = true;
        is_cancel = true;
      }
      : button
      {
        label = "HELP...";
        action = "(`aa4 3 4)";
        key = "`a3a7";
        width = 10;
        fixed_width = true;
      }
      }
   }
a3 : dialog
    {
      height = 10;
      fixed_height = true;
      key = "`a3a1";
      width = 40;
      fixed_width = true;
      spacer_1;
      : row
      {
      : column
      {
      : radio_column
      {
       key = "`a3a1a";
       fixed_width = true;
      :radio_button
      {
       key = "`a3a2";
       label = "Full Size";
       value = "0";
      }
      :radio_button
      {
       key = "`a3a3";
       label = "Sheet Scale";
       value = "0";
      }
      :radio_button
      {
       key = "`a3a4";
       label = "Detail Scale";
       value = "0";
      }
      }
      }
      : column
      {
      : row
      {
      spacer_1;
      spacer_1;
      }
      }
      : column
      {
      : text
      {
       key = "`a3a2a";
       alignment = right;
       width = 10;
       fixed_width = true;
      }
      : text
      {
       key = "`a3a3a";
       alignment = right;
       width = 10;
       fixed_width = true;
      }
      : text
      {
       key = "`a3a4a";
       alignment = right;
       width = 10;
       fixed_width = true;
      }
      }
      : column
      {
      spacer_1;
      }
      }
      spacer_1;
      : row
      {
      : button
      {
        label = "OK";
        action = "(`aa12)";
        key = "`a3a5";
        width = 10;
        fixed_width = true;
        allow_accept = true;
      }
      : button
      {
        label = "Cancel";
        is_default = true;
        action = "(done_dialog)";
        key = "`a3a6";
        width = 10;
        fixed_width = true;
        is_cancel = true;
      }
      : button
      {
        label = "HELP...";
        action = "(`aa4 5 6)";
        key = "`a3a7";
        width = 10;
        fixed_width = true;
      }
      }
    }
a4 : dialog
    {
      key = "`a4a1";
      : image_button
      {
        key = "`a4a2";
        is_default = true;
        action = "(`aa5)";
        color = graphics_background;
        width = 50;
        height = 22;
        aspect_ratio = 0.0;
      }
    }
a5 : dialog
    {
      height = 10;
      fixed_height = true;
      width = 40;
      fixed_width = true;
      key = "`a5a1";
      : column
      {
      spacer_1;
      spacer_1;
      : row
      {
      : column
      {
      : text
      {
       label = "Plotted units=";
       alignment = left;
      }
      spacer_1;
      : text
      {
       label = "Drawing units=";
       alignment = left;
      }
      }
      spacer_1;
      : column
      {
      : edit_box
      {
        key = "`a5a2";
        edit_width = 8;
        edit_limit = 30;
      }
      spacer_1;
      : edit_box
      {
        key = "`a5a3";
        edit_width = 8;
        edit_limit = 30;
      }
      }
      : column
      {
      spacer_1;
      }
      }
      }
      spacer_1;
      : row
      {
      : button
      {
        label = "OK";
        action = "(`aa13 1)";
        key = "`a5a4";
        width = 10;
        fixed_width = true;
        allow_accept = true;
      }
      : button
      {
        label = "Cancel";
        is_default = true;
        action = "(done_dialog)";
        key = "`a5a5";
        width = 10;
        fixed_width = true;
        is_cancel = true;
      }
     : button
      {
        label = "HELP...";
        key = "`a5a6";
        width = 10;
        fixed_width = true;
        action = "(`aa4 7 8)";
      }
      }
    }
a6 : dialog
    {
      height = 10;
      fixed_height = true;
      width = 40;
      fixed_width = true;
      key = "`a6a1";
      : column
      {
      spacer_1;
      : row
      {
      : column
      {
      : text
      {
       label = "Plotted units=";
       alignment = left;
      }
      spacer_1;
      : text
      {
       label = "Drawing units=";
      }
      }
      spacer_1;
      : column
      {
      : edit_box
      {
        key = "`a6a2";
        edit_width = 8;
        edit_limit = 30;
      }
      spacer_1;
      : edit_box
      {
        key = "`a6a3";
        edit_width = 8;
        edit_limit = 30;
      }
      }
      : column
      {
      spacer_1;
      }
      }
      }
      spacer_1;
      spacer_1;
      : row
      {
      : button
      {
        label = "OK";
        action = "(`aa13 2)";
        key = "`a6a4";
        width = 10;
        fixed_width = true;
        allow_accept = true;
      }
      : button
      {
        label = "Cancel";
        is_default = true;
        action = "(done_dialog)";
        key = "`a6a5";
        width = 10;
        fixed_width = true;
        is_cancel = true;
      }
     : button
      {
        label = "HELP...";
        key = "`a6a6";
        width = 10;
        fixed_width = true;
        action = "(`aa4 9 10)";
      }
      }
    }    