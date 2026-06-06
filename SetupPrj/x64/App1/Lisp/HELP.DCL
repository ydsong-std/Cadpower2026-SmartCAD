
dcl_settings : default_dcl_settings { audit_level = 0;}

hp : dialog {
   label = "HELP SLIDE";
   : list_box
   {
      label        = "Help command list";
      key          = "hp_list";
      width        = 35;
      height       = 15;
      allow_accept = true;
   }
   spacer_1;
   ok_cancel;
}
