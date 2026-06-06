
escal : dialog {
  label = "에스컬레이터 입면 그리기";
  : row {
    : image_button {
      key = "esc_1";
      width = 15;
      aspect_ratio = 0.75;
      color = 0;
      allow_accept = true;
    }
    : image_button {
      key = "esc_2";
      width = 15;
      aspect_ratio = 0.75;
      color = 0;
      allow_accept = true;
    }
    : image_button {
      key = "esc_3";
      width = 15;
      aspect_ratio = 0.75;
      color = 0;
      allow_accept = true;
    }
  }
  : row {
    : boxed_row {
      : edit_box {
	label = "층수:";
	key   = "esc_flno";
	edit_width = 9;
	edit_limit = 5;
      }
    }
    : boxed_row {
      : button {
	 label = "레이어";
	 key   = "esc_layer";
	 width = 17;
      }
      : text_part{
	key="esc_lay_txt";
	width=5;
      }
    }
  }
  spacer_1;
  ok_cancel;
}
