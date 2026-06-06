//
//    SHT_MNG.DCL
//
//    (C) Copyright 1993 by GUNCAD CO.
//
//    By James
//    1993/8/9
//
//   Description
//
//   For using sht_mng.lsp
//   sht_mng.lsp is called by default.lsp
//
//   REVISION
//
//

//dcl_settings : default_dcl_settings { audit_level = 3; }

sht_mng
: dialog {
    aspect_ratio = 0;
    label = "SHEET MANAGER";
    : edit_box {
                label = "Sheet :";
                key = "current";
    }
	spacer;
    : row {
        : list_box {
            label = "Sheet Size";
            key   = "list_box";
            width = 20;
            height = 5;
        }
        : column {
            spacer_1;
            : row {
                : button {
                    label = "Sheet Type";
                    key   = "dwg_sht";
                    width = 12;
                }
            }
            spacer_1;
            : row {
                : button {
                    label = "Add";
                    key   = "add";
					width = 10;
                }
                : button {
                    label = "Delete";
                    key   = "del";
					width = 10;
                }
            }
            : button {
                    label = "Sheet Insert & Make";
                    key   = "sht_ins";
            }
            
        }
    }
    spacer_1;
    ok_cancel;
    errtile;
}

