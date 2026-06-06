//
//    FILENAME.DCL
//
//    (C) Copyright 1993 by GUNCAD CO.
//
//    By James
//    1993/8/9
//
//   Description
//
//
//   REVISION
//
//


default
: dialog {
    aspect_ratio = 0;
    label = "DEFAULT MANAGER";
    : boxed_column {
        label = "Current";
        : row {
            : button {
                label       = "Menu File";
                mnemonic    = "F";
                key         = "menu";
                width       = 15;
                fixed_width = true;
            }
            : toggle {
                key = "menu_ox";
            }
            : text {
                key        = "menu_file";
                width=30;
            }
        }
        : row {
            : button {
                label       = "Sheet Manager";
                mnemonic    = "h";
                key         = "sht_mng";
                width       = 15;
                fixed_width = true;
            }
            : toggle {
                key = "sheet_ox";
            }
            : text {
                key         = "sheet";
                width=30;
            }
        }
        : row {
            : button {
                label       = "Layer Manager";
                mnemonic    = "a";
                key         = "lay_mng";
                width       = 15;
                fixed_width = true;
            }
            : toggle {
                key = "layer_ox";
            }
            : text {
                key         = "layer";
                width=30;
            }
        }
        : row {
            : toggle {
                key = "scale_ox";
                label      =  "Scale     :";
            }
            : edit_box {
                mnemonic   = "c";
                key        = "scale";
                edit_width = 6;
                edit_limit = 6;
            }
            spacer;
            spacer;
            spacer;
            : toggle {
                key = "save_time_ox";
                label      = "Save Time :";
            }
            : edit_box {
                mnemonic   = "T";
                key        = "save_time";
                edit_width = 3;
                edit_limit = 3;
            }
        }
        : row {
            : toggle {
                label = "Set Dim";
                key   = "dim_ox";
                mnemonic   = "D";
            }
            : toggle {
                label      = "Purge";
                mnemonic   = "P";
                key        = "purge_ox";
            }
            : toggle {
                label      = "Jinhangl";
                mnemonic   = "J";
                key        = "jin_ox";
            }
        }
    }
    : row {
        : button {
            label       = "Dim Manager";
            mnemonic    = "i";
            key         = "dim_mng";
            width       = 15;
            fixed_width = true;
        }
        : button {
            label       = "Save File";
            mnemonic    = "v";
            key         = "save";
            width       = 15;
            fixed_width = true;
        }
        : button {
            label       = "Read File";
            mnemonic    = "R";
            key         = "read";
            width       = 15;
            fixed_width = true;
        }
    }
    spacer_1;
    ok_cancel;
    errtile;
}


