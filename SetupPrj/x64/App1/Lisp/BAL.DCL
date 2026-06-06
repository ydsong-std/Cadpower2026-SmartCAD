//-------------------------------------------------------------------------//
// 3D balcony draw                                                         //

dcl_settings : default_dcl_settings { audit_level = 0;}

bal : dialog {
   label = "3D Balcony Draw";
   : column
   {
      : row
      {
         : image_button
         {
            key          = "baluster_img";
            color        = graphics_background;
            allow_accept = true;
            width        = 20;
            aspect_ratio = 0.75;
         }
         : column
         {
            : boxed_radio_column
            {
               label = "Baluster type";
               : radio_button
               {
                  label = "Box";
                  key   = "bal_box";
               }
               : radio_button
               {
                  label = "Cylinder";
                  key   = "bal_cyl";
               }
            }
            : edit_box
            {
               label = "Slab  thick : ";
               key   = "slab_thk";
            }
            : edit_box
            {
               label = "Balcony hgt : ";
               key   = "bal_hgt";
            }
         }
      }
      : row
      {
         : column
         {
            : boxed_column
            {
               label = "Front";
               : edit_box
               {
                  label = "Total len : ";
                  key   = "ft_len"; 
               }
               : edit_box
               {
                  label = "X     len : ";
                  key   = "fx_len";
               }
            }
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
         }
         : column
         {
            : boxed_column
            {
               label = "Side";
               : edit_box
               {
                  label = "Total len : ";
                  key   = "st_len";
               }
               : edit_box
               {
                  label = "X     len : ";
                  key   = "sx_len";
               }
            }
            : row
            {
               : button
               {
                  label    = "Baluster...";
                  key      = "bal_col";
                  mnemonic = "C";
               }
               : image_button 
               {
                  key         = "bal_img";
                  height      = 1;
                  width       = 3;
                  fixed_width = true;
                  alignment   = left;
               }
               : text 
               {
                  key    = "bal_txt";
                  width  = 12;
               }
            }
         }
      }
   }
   spacer_1;
   ok_cancel;
}