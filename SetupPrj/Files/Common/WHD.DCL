dcl_settings : default_dcl_settings { audit_level = 0; }
wall_hatch:dialog{
 label="해치 타입 선택";
 :row{
  :image_button{
    key="0";
    color=0;
    width=16;
    aspect_ratio=0.75;
    fixed_width=true;
    allow_accept=true;
  }
  :image_button{
    key="1";
    color=0;
    width=16;
    aspect_ratio=0.75;
    fixed_width=true;
    allow_accept=true;
  }
  :image_button{
    key="2";
    color=0;
    width=16;
    aspect_ratio=0.75;
    fixed_width=true;
    allow_accept=true;
  }
 }
 :row{
  :image_button{
    key="3";
    color=0;
    width=16;
    aspect_ratio=0.75;
    fixed_width=true;
    allow_accept=true;
  }
  :image_button{
    key="4";
    color=0;
    width=16;
    aspect_ratio=0.75;
    fixed_width=true;
    allow_accept=true;
  }
  :image_button{
    key="5";
    color=0;
    width=16;
    aspect_ratio=0.75;
    fixed_width=true;
    allow_accept=true;
  }
 }
 :radio_row{
  :radio_button{
   label="평면-1";
   key="whd6";
   mnemonic="1";
  }
  :radio_button{
   label="평면-2";
   key="whd7";
   mnemonic="2";
  }
  :radio_button{
   label="단면";
   key="whd8";
   mnemonic="S";
  }
 }
 spacer_1;
 ok_cancel;
}

wallhat : dialog {
    label = "벽 해치 그리기";
    : row {
        : boxed_column {
            label = "선택된 해치타입";
            : image_button {
                key = "hat_image";
                color = 0;
                height = 8.5;
                aspect_ratio = 1.3333;
            }
        }
        : boxed_column {
            label = "벽체 설정";
            spacer;
            : radio_row {
                label = "벽체 형태";
                : radio_button {
                    label = "이중";
                    key   = "double";
                    mnemonic  = "D";
                }
                : radio_button {
                    label = "단일";
                    key   = "single";
                    mnemonic  = "S";
                }
            }
            spacer;
            : edit_box {
                label    = "벽체 총두께";
                key        = "total_width";
                edit_width = 5;
                edit_limit = 5;
                mnemonic = "T";
            }
            : edit_box {
                label    = "좌측벽 두께";
                key        = "left_width";
                edit_width = 5;
                edit_limit = 5;
                mnemonic = "L";
            }
            : edit_box {
                label    = "우측벽 두께";
                key        = "right_width";
                edit_width = 5;
                edit_limit = 5;
                mnemonic = "R";
            }
            spacer;
        }
    }
    :button{
      label="해치 타입 선택...";
      key = "whd_type";
      mnemonic = "S";
    }
    : boxed_row {
        label = "중심선 위치";
        : edit_box {
            label    = "위치";
            key        = "left_margin";
            edit_width = 4;
            edit_limit = 4;
            mnemonic = "m";
        }
        : radio_row {
            : radio_button {
                label    = "좌측";
                key        = "left_loc";
                mnemonic = "e";
            }
            : radio_button {
                label    = "중심선";
                key        = "center_loc";
                mnemonic = "n";
            }
            : radio_button {
                label    = "우측";
                key        = "right_loc";
                mnemonic = "i";
            }
        }
    }
    : boxed_row {
        label = "해치 설정";
        fixed_width  = true;
        : edit_box {
            label = "축척 :" ;
            key = "hat_scale";
            edit_width = 5;
            edit_limit = 5;
            mnemonic = "c";
        }
        spacer;
        : edit_box {
            label = "각도 :";
            key = "hat_angle";
            edit_width = 5;
            edit_limit = 5;
            mnemonic = "g";
        }
        spacer;
        : edit_box {
            label = "간격 :";
            key = "hat_space";
            edit_width = 5;
            edit_limit = 5;
            mnemonic = "p";
        spacer;            
        }
    }
    : boxed_column {
        label = "레이어, 색상 설정";
        : row {
            fixed_width = true;
            : button {
                label    = "레이어";
                key      = "walh_name1";
                mnemonic = "H";
            }
            : text {
                key        = "walh_name2";
                width = 11;
            }
            : text {
                label    = "색상 :";
            }
            : image_button {
                key    = "walh_simage";
                color  = 0;
                width  = 3;
                aspect_ratio = 0.9;
            }
            : text {
                key   = "walh_stext";
                width = 11;
            }
        }
    }
    ok_cancel; //_help;
} // end dialog - col

