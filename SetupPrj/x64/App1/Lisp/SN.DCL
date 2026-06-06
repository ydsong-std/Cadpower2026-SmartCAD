sn : dialog {
   label = "스냅, 유닛각도 지정";
   : boxed_column {
       label = " 이미지 선택 ";
     : row {
       : radio_button {
          label    = "Units";
          mnemonic = "U";
          key      = "sn4";
       }
       : radio_button {
          label    = "Snap";
          mnemonic = "S";
          key      = "sn5";
       }
     }
     : row {
        : icon_image {  key = "sn1"; aspect_ratio=0.75; }
        : icon_image {  key = "sn2"; aspect_ratio=0.75; }
        : icon_image {  key = "sn3"; aspect_ratio=0.75; }
     }
   }
   spacer_1;
   ok_cancel;
}

