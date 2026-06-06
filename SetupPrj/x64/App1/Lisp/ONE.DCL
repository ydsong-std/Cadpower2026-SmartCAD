
dcl_settings : default_dcl_settings { audit_level = 0;}

one : dialog {
   label = " ONE KEY ";
   : list_box
   {
      label        = "AutoCAD command list";
      key          = "one_list";
      width        = 35;
      height       = 15;
      allow_accept = true;
   }
   spacer_1;
   ok_cancel;
}

pone : dialog {
   label = " POWER ONE KEY ";
   : list_box
   {
      label        = "CADPOWER command list";
      key          = "pone_list";
      width        = 40;
      height       = 15;
      allow_accept = true;
   }
   spacer_1;
   ok_cancel;
}
