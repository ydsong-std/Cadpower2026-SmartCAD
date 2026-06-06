
sub_sec :dialog {
   label = "BEAM OF SUB SLAB";
   initial_focus = "_hgt";
   : edit_box {
      label = " Height: ";
      key   = "_hgt";
      width = 4;
   }
   : edit_box {
      label = " Width : ";
      key   = "_wid";
      width = 4;
   }
   : edit_box {
      label = " Left Width of Center: ";
      key   = "l_wid";
      width = 4;
   }
   spacer_1;
   ok_cancel;
}
