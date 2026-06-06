dcl_settings : default_dcl_settings { audit_level = 0; }

smd : dialog {
    label = "STRUCTURE MARK DRAW";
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
        : row { func_sel1; func_sel2;  func_sel3;   }
        : row { func_sel4; func_sel5;  func_sel6;   }
        : row { func_sel7; func_sel8;  func_sel9;  }
    }
    : row {
        fixed_width = true; alignment = centered;
    }
      spacer_1;
        ok_cancel; //_help;
}
func_sel1  : column { : icon_image { key = "1";  width = 12; aspect_ratio=0.75; } }
func_sel2  : column { : icon_image { key = "2";  width = 12; aspect_ratio=0.75; } }
func_sel3  : column { : icon_image { key = "3";  width = 12; aspect_ratio=0.75; } }
func_sel4  : column { : icon_image { key = "4";  width = 12; aspect_ratio=0.75; } }
func_sel5  : column { : icon_image { key = "5";  width = 12; aspect_ratio=0.75; } }
func_sel6  : column { : icon_image { key = "6";  width = 12; aspect_ratio=0.75; } }
func_sel7  : column { : icon_image { key = "7";  width = 12; aspect_ratio=0.75; } }
func_sel8  : column { : icon_image { key = "8";  width = 12; aspect_ratio=0.75; } }
func_sel9  : column { : icon_image { key = "9";  width = 12; aspect_ratio=0.75; } }
