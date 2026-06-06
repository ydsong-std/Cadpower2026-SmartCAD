dcl_settings : default_dcl_settings { audit_level = 0; }
wall_hatch:dialog{
 label="PLAN WALL HATCH DRAW.";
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
   label="PLAN-1";
   key="whd6";
   mnemonic="1";
  }
  :radio_button{
   label="PLAN-2";
   key="whd7";
   mnemonic="2";
  }
  :radio_button{
   label="SECT";
   key="whd8";
   mnemonic="S";
  }
 }
 spacer_1;
 ok_cancel;
}

wallhat : dialog {
    label = "WALL HATCH DRAW PROGRAM";
    : row {
        : boxed_column {
            label = "Wall Hatch type";
            : image_button {
                key = "hat_image";
                color = 0;
                height = 8.5;
                aspect_ratio = 1.3333;
            }
        }
        : boxed_column {
            label = "Wall defined";
            spacer;
            : radio_row {
                label = "Wall type";
                : radio_button {
                    label = "Double";
                    key   = "double";
                    mnemonic  = "D";
                }
                : radio_button {
                    label = "Single";
                    key   = "single";
                    mnemonic  = "S";
                }
            }
            spacer;
            : edit_box {
                label    = "Total Width";
                key        = "total_width";
                edit_width = 8;
                edit_limit = 8;
                mnemonic = "T";
            }
            : edit_box {
                label    = "Left  Width";
                key        = "left_width";
                edit_width = 8;
                edit_limit = 8;
                mnemonic = "L";
            }
            : edit_box {
                label    = "Right Width";
                key        = "right_width";
                edit_width = 8;
                edit_limit = 8;
                mnemonic = "R";
            }
            spacer;
        }
    }
    :button{
      label="Select Wall Hatch Draw Type ...";
      key = "whd_type";
      mnemonic = "S";
    }
    : boxed_row {
        label = "Center Line Location.";
        : edit_box {
            label    = "Left Margin";
            key        = "left_margin";
            edit_width = 6;
            edit_limit = 6;
            mnemonic = "m";
        }
        : radio_row {
            : radio_button {
                label    = "Left";
                key        = "left_loc";
                mnemonic = "e";
            }
            : radio_button {
                label    = "Center";
                key        = "center_loc";
                mnemonic = "n";
            }
            : radio_button {
                label    = "Right";
                key        = "right_loc";
                mnemonic = "i";
            }
        }
    }
    : boxed_row {
        label = "Hatch Option.";
        fixed_width  = true;
        : edit_box {
            label = "Scale" ;
            key = "hat_scale";
            edit_width = 4;
            edit_limit = 4;
            mnemonic = "c";
        }
        spacer;
        : edit_box {
            label = "Angle";
            key = "hat_angle";
            edit_width = 3;
            edit_limit = 3;
            mnemonic = "g";
        }
        spacer;
        : edit_box {
            label = "Spacing";
            key = "hat_space";
            edit_width = 4;
            edit_limit = 4;
            mnemonic = "p";
        }
        :spacer{
           width=10;
        }
    }
    : boxed_column {
        label = "Layer, Color Type";
        : row {
            fixed_width = true;
            : button {
                label    = "Hatch Layer";
                key      = "walh_name1";
                mnemonic = "H";
            }
            : text {
                key        = "walh_name2";
                width = 11;
            }
            : text {
                label    = "Hatch Color:";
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

