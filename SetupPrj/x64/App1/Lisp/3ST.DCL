//-------------------------------------------------------------------------//
// 3D stair draw                                                           //

dcl_settings : default_dcl_settings { audit_level = 0;}

st3 : dialog {
   label = "3D Stair Draw";
   : column
   {
      : boxed_row
      {
         label = "Stair type";
         : image_button
         {
            key          = "st_l";
            color        = graphics_background;
            allow_accept = true;
            width        = 15;
            aspect_ratio = 0.75;
         }
         : image_button
         {
            key          = "st_u";
            color        = graphics_background;
            allow_accept = true;
            width        = 15;
            aspect_ratio = 0.75;
         }
         : image_button
         {
            key          = "st_s";
            color        = graphics_background;
            allow_accept = true;
            width        = 15;
            aspect_ratio = 0.75;
         }
      }
      : boxed_row
      {
         label = "Gerneral";
         : column
         {
            : edit_box
            {
               label = "Tread  width : ";
               key   = "t_wid";
            }
            : edit_box
            {
               label = "Tread length : ";
               key   = "t_len";
            }
            : edit_box
            {
               label = "Tread number : ";
               key   = "t_num";
            }
         }
         : column
         {
            : edit_box
            {
               label = "Landing  width : ";
               key   = "l_wid";
            }
            : edit_box
            {
               label = "Floor   height : ";
               key   = "f_hgt";
            }
            : edit_box
            {
               label = "Slab thickness : ";
               key   = "s_thk";
            }
         }
      }
      : row
      {
         : boxed_radio_column
         {
            label = "Handrail";
            : radio_button
            {
               label = "Both";
               key   = "h_both";
            }
            : radio_button
            {
               label = "Left";
               key   = "h_left";
            }
            : radio_button
            {
               label = "Right";
               key   = "h_right";
            }
            : radio_button
            {
               label = "None";
               key   = "h_none";
            }
         }
         : boxed_row
         {
            label = "Section";
            : icon_image { key = "t_con";}
            : icon_image { key = "t_st1";}
            : icon_image { key = "t_st2";}
         }
      }
      : row
      {
         : row
         {
            : button
            {
               label    = "Slab...";
               key      = "slb_col";
               mnemonic = "C";
            }
            : image_button 
            {
               key         = "slb_img";
               height      = 1;
               width       = 3;
               fixed_width = true;
               alignment   = left;
            }
            : text 
            {
               key    = "slb_txt";
               width  = 12;
            }
         }
         : row
         {
            : button
            {
               label    = "Handrail...";
               key      = "3st_col";
               mnemonic = "C";
            }
            : image_button 
            {
               key         = "3st_img";
               height      = 1;
               width       = 3;
               fixed_width = true;
               alignment   = left;
            }
            : text 
            {
               key    = "3st_txt";
               width  = 12;
            }
         }
      }
   }
   spacer_1;
   ok_cancel;
}


