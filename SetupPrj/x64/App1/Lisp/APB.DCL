apb : dialog {
    label = "APERTURE / PICKBOX";
    : row {
        : radio_button {
           label     = "Aperture";
           mnemonic  = "A";
           key       = "aa";
        }
        :radio_button {
          label     = "Pickbox";
          mnemonic  = "P";
          key       = "pp";
        }
     }
    : boxed_column
    {
    label = "Select Box Size";
    : row { : icon_image {  key = "1"; }
            : icon_image {  key = "2"; }
            : icon_image {  key = "3"; }
    }
    : row { : icon_image {  key = "4"; }
            : icon_image {  key = "5"; }
            : icon_image {  key = "6"; }
    }
    : row { : icon_image {  key = "7"; }
            : icon_image {  key = "8"; }
            : icon_image {  key = "9"; }
    }}
    spacer_1;
    ok_cancel;
}

