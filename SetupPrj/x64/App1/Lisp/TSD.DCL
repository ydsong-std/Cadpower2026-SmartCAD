dcl_settings : default_dcl_settings { audit_level = 0; }

tsd : dialog {
    label = "TAG SYMBOL DRAW";
    aspect_ratio = 0;
    : row {
        fixed_width = true;
        alignment = centered;
        : text {
            label = "      ";
            width = 40;
            alignment = centered;
        }
    }
    : column {
        : row { func_sel1; func_sel2;  func_sel3;  func_sel4; }
        : row { func_sel5; func_sel6;  func_sel7;  func_sel8; }
        : row { func_sel9; func_sel10; func_sel11; func_sel12; }
    }
    : radio_row {
        fixed_width = true;
        : radio_button { key = "radio_key1"; width = 10; label = "Style 1"; }
        : radio_button { key = "radio_key2"; width = 10; label = "Style 2"; }
    }
      spacer_1;
        ok_cancel; //_help;
}

func_sel1  : column { : icon_image { key = "0";  width = 12; aspect_ratio=0.75; } }
func_sel2  : column { : icon_image { key = "1";  width = 12; aspect_ratio=0.75; } }
func_sel3  : column { : icon_image { key = "2";  width = 12; aspect_ratio=0.75; } }
func_sel4  : column { : icon_image { key = "3";  width = 12; aspect_ratio=0.75; } }
func_sel5  : column { : icon_image { key = "4";  width = 12; aspect_ratio=0.75; } }
func_sel6  : column { : icon_image { key = "5";  width = 12; aspect_ratio=0.75; } }
func_sel7  : column { : icon_image { key = "6";  width = 12; aspect_ratio=0.75; } }
func_sel8  : column { : icon_image { key = "7";  width = 12; aspect_ratio=0.75; } }
func_sel9  : column { : icon_image { key = "8";  width = 12; aspect_ratio=0.75; } }
func_sel10 : column { : icon_image { key = "9";  width = 12; aspect_ratio=0.75; } }
func_sel11 : column { : icon_image { key = "10"; width = 12; aspect_ratio=0.75; } }
func_sel12 : column { : icon_image { key = "11"; width = 12; aspect_ratio=0.75; } }


