//-------------------------------------------------------------------------//
// Elevation draw.                                                         //
// 1993. 12. 21.                                                           //

dcl_settings : default_dcl_settings { audit_level = 0;}

elv : dialog {
   label = "Elevation draw";
   : column
   {
      : radio_button
      {
         label    = "Front elevation";
         key      = "front";
         mnemonic = "F";
      }
      : radio_button
      {
         label    = "Back  elevation";
         key      = "back";
         mnemonic = "B";
      }
      : radio_button
      {
         label    = "Left  elevation";
         key      = "left";
         mnemonic = "L";
      }
      : radio_button
      {
         label    = "Right elevation";
         key      = "right";
         mnemonic = "R";
      }
   } // end column
   spacer_1;
   ok_cancel;
} // end elv.dcl

//-------------------------------------------------------------------------//

