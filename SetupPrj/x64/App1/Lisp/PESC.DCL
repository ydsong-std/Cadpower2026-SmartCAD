
plan_esc : dialog {
  label = "에스컬레이터 평면 그리기";
  : boxed_radio_row {
    label = "폭";
    : radio_button {
      label = "1200";
      key   = "p_wid_12";
    }
    : radio_button {
      label = "800";
      key   = "p_wid_8";
    }
  }
  : edit_box {
    label = "거리 : ";
    key   = "p_dist";
  }
  : edit_box {
    label = "방향: ";
    key   = "p_direct";
  }
  : boxed_row {
    : button {
       label = "레이어";
       key   = "p_layer";
    }
    : text_part{
      key="p_lay_txt";
      width=5;
    }
  }
  spacer_1;
  ok_cancel;
}
