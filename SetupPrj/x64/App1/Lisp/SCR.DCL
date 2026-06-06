dcl_settings : default_dcl_settings { audit_level = 0; }
scr_main : dialog  {
    : row { : text { key = "sce_file_label1"; label = "FILE:";}
        : text {
            key   = "sce_file_name";
            label = "                                    ";
                   //123456789 123456789 12345678________
    }   }
    : row {
        : text { label = " SLIDE NAME : "; }
        : text { key   = "sce_sld_name"; label = "                                       "; }
    }
    : row {
        : text { label = " FUNCTION NAME : "; }
        : text { key   = "sce_fun_name"; label = "                                    "; }
    }
    : row {
        : button { label="New "; key="scb_file_new";
                   fixed_width=true; width = 9; mnemonic = "N"; }
        : button { label="Open"; key="scb_file_open";
                   fixed_width=true; width = 9; mnemonic = "O"; }
        : button { label="SLIDE DRAW";key="scb_draw";
                   fixed_width=true; width = 10;
                   alignment = centered; mnemonic = "x"; }
        : button { label="SLIDE MAKE";key="scb_make";
                   fixed_width=true; width = 10;
                   alignment = centered; mnemonic = "x"; }
        : button { label=" Exit "; key="cancel"; fixed_width=true;
                   width = 6;  alignment = centered;
                   is_cancel = true; mnemonic = "x"; }
    }
    aspect_ratio = 0;
    label = "SLIDE MENU ";
    : text {
        label = "LOCATE, DISCRIPT, COMMAND ";
              //12345678901234567890123456789012345
        text = "sce_label";
    }
    : list_box { key = "scl_list1"; width =  15; height = 5; }
    : row {
        : button { label = "Append"; key = "scb_append"; fixed_width = true; width = 6; alignment = centered; mnemonic = "A"; }
        : button { label = "Insert ";key = "scb_insert"; fixed_width = true; width = 6; alignment = centered; mnemonic = "I"; }
        : button { label = "Delete"; key = "scb_delete"; fixed_width = true; width = 6; alignment = centered; mnemonic = "D"; }
        : button { label = " Save "; key = "scb_file_save";  fixed_width = true; width = 6; mnemonic = "S"; }
        : button { label = "Save As";key = "scb_file_saveas";fixed_width = true; width = 6; mnemonic = "S"; } }
    : column {
        key   = "scg_garder";
        fixed_width = true;
        : row {
            : edit_box { label=" Row ";         key="sce_numrow"; mnemonic="N"; edit_width= 2; edit_limit= 2; }
            : edit_box { label=" Column";       key="sce_numcol"; mnemonic="N"; edit_width= 2; edit_limit= 2; }
            : edit_box { label=" Descript name";key="sce_desc";   mnemonic="C"; edit_width=25; edit_limit=25; }
        }
        : edit_box { label=" Command";key = "sce_comm"; mnemonic = "C"; edit_width=45; edit_limit=255; }

    }
    errtile;
}

scr_newmod : dialog {
    label = /*MSG362*/"Drawing Modification";
    initial_focus = "save";
    : column {
        : text {
            label = /*MSG363*/"The current drawing has been changed.";
            alignment = centered;
        }
        : row {
            : button {
                label = /*MSG364*/"Save Changes...";
                is_default = true;
                mnemonic = /*MSG365*/"S";
                key = "scr_save";
            }
            : button {
                label = /*MSG366*/"Discard Changes";
                is_cancel = true;
                mnemonic = /*MSG367*/"D";
                key = "scr_discard";
            }
            : button {
                label = /*MSG368*/"Cancel Command";
                is_cancel = true;
                mnemonic = /*MSG369*/"C";
                key = "scr_cancel";
            }
        }
    }
}

scr_proto : dialog {
    label = " SLIDE MENU SETTING ";
    
    : edit_box {
        label="  FUNCTION NAME ";
        key = "sce_spfun";
        mnemonic = "r";
        edit_width= 15;
        edit_limit= 15;
    }
    : edit_box {
        label="  SLIDE NAME    ";
        key = "sce_spsld";
        mnemonic = "r";
        edit_width= 15;
        edit_limit= 15;
    }
    : edit_box {
        label="  Number of rows";
        key = "sce_sprow";
        mnemonic = "r";
        edit_width= 2;
        edit_limit= 2;
    }
    : edit_box {
        label="  Number of column";
        key = "sce_spcol";
        mnemonic = "c";
        edit_width= 2;
        edit_limit= 2;
    }
    ok_cancel; //_help;
}

scr_drawtype : dialog {
    label = " SLIDE MENU TYPE ";
    fixed_width = true;
    : toggle {
        label = "Number text draw ";
        key = "sctd_number";
    }
    : toggle {
        label = "Discript text draw ";
        key = "sctd_disctxt";
    }
    : toggle {
        label = "Command text draw ";
        key = "sctd_cmdtxt";
    }


    : row {
        label = "SLIDE TYPE";
        : image_button {
            key = "scid_2dbox";
            fixed_width = true;
            height       = 5;
            aspect_ratio = 1.34;
            color        = 0;
        }
        : image_button {
            key = "scid_3dbox";
            fixed_width = true;
            height       = 5;
            aspect_ratio = 1.34;
            color        = 0;
        }
    }
    ok_cancel; //_help;
}

