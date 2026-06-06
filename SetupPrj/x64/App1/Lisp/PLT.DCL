//-------------------------------------------------------------------------//
// 3D Plot Type Layout                                                     //

dcl_settings : default_dcl_settings { audit_level = 0;}

plt : dialog {
   label = "Plot Layout";
   : row
   {
      : boxed_column
      {
         label = "Layout...";
         : row
         {
            : image_button
            {
               key          = "pl1";
               color        = graphics_background;
               allow_accept = true;
               width        = 15;
               aspect_ratio = 0.7;
            }
            : image_button
            {
               key          = "pl2";
               color        = graphics_background;
               allow_accept = true;
               width        = 15;
               aspect_ratio = 0.7;
            }
         }
         : row
         {
            : image_button
            {
               key          = "pl3";
               color        = graphics_background;
               allow_accept = true;
               width        = 15;
               aspect_ratio = 0.7;
            }
            : image_button
            {
               key          = "pl4";
               color        = graphics_background;
               allow_accept = true;
               width        = 15;
               aspect_ratio = 0.7;
            }
         }
      }
      : boxed_column
      {
         label = "Display";
         : radio_button
         {
            label    = "Plan        (P)";
            key      = "pl";
            mnemonic = "P";
         }
         : radio_button
         {
            label    = "Front       (F)";
            key      = "fr";
            mnemonic = "F";
         }
         : radio_button
         {
            label    = "Back        (B)";
            key      = "ba";
            mnemonic = "B";
         }
         : radio_button
         {
            label    = "Left        (L)";
            key      = "le";
            mnemonic = "L";
         }
         : radio_button
         {
            label    = "Right       (R)";
            key      = "ri";
            mnemonic = "R";
         }
         : radio_button
         {
            label    = "Isometric   (I)";
            key      = "is";
            mnemonic = "I";
         }
         : radio_button
         {
            label    = "Axonometric (A)";
            key      = "ax";
            mnemonic = "A";
         }
         : radio_button
         {
            label    = "perSpective (S)";
            key      = "pe";
            mnemonic = "S";
         }
      }
   }
   spacer_1;
   ok_cancel;
}
