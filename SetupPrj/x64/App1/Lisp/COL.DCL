//----------------------
// COLUMN.DCL
//----------------------
dcl_settings : default_dcl_settings { audit_level = 0; }

clmn : dialog  {
 // aspect_ratio = 0;
    label = "COLUMN LIST DRAW";

    : row {
        : text {
            label = "FILE:";
        }
        : text {
            key   = "cme_file_name";
            label = "                                       ";
        }
        : button {
            label = "New ";
            key = "cmb_file_new";
            fixed_width     = true;
            width           = 9;
            mnemonic = "N";
        }
        : button {
            label = "Open";
            key = "cmb_file_open";
            fixed_width     = true;
            width           = 9;
            mnemonic = "O";
        }
    }
    aspect_ratio = 0;

    : list_box {
        //label = "Lo Column Name      T Wid- Dep- Main  Steel   HOOP HopH HopY HY   HX   WB PL Subc-ty    ";
        label = "Lo Column Name      T Wid- Dep- Main  Steel   HOOP HopH HopY HY   HX";//   WB PL";// Subc-ty    ";
               //12 1234567890123456 1 1234 1234 1234 12121212 1234 1234 1234 1234 1234 12 12 1234 12
               //123456789012345678901234567890123456789012345678901234567890123456789012345678901234
               //         1         2         3         4         5         6         7         8
        key = "cml_list1";
        width =  65;
        height = 5;
        allow_accept = true;
    }
    : row {
        : button {
            label = "Append";
            key = "cmb_append";
            fixed_width     = true;
            width           = 6;
            alignment = centered;
            mnemonic = "A";
        }
        : button {
            label = "Insert";
            key   = "cmb_insert" ;
            fixed_width     = true;
            width           = 6;
            alignment = centered;
            mnemonic = "I";
        }
        : button {
            label = "Delete";
            key   = "cmb_delete";
            fixed_width     = true;
            width           = 8;
            alignment = centered;
            mnemonic = "D";
        }
        : button {
            label = "Save";
            key = "cmb_file_save";
            fixed_width     = true;
            width           = 9;
            mnemonic = "S";
        }
        : button {
            label = "Save As";
            key = "cmb_file_saveas";
            fixed_width     = true;
            width           = 9;
            mnemonic = "S";
        }
        : button {
            label = " Run  ";
            key = "cmb_run";
            fixed_width     = true;
            width           = 8;
            alignment = centered;
            mnemonic = "R";
        }
        : button {
            label = " Exit  ";
            key = "cancel";
            fixed_width     = true;
            width           = 8;
            alignment = centered;
            is_cancel       = true;
            mnemonic = "x";
        }
    }
    : row {
        key   = "cmg_column";
        : boxed_column {
            label = "Column";
            : edit_box {
                label="Location";
                key = "cme_loc";
                mnemonic = "L";
                edit_width=10;
                edit_limit=10;
                allow_accept = true;
            }
            : edit_box {
                label="Name";
                key = "cme_cname";
                mnemonic = "N";
                edit_width=10;
                edit_limit=20;
                allow_accept = true;
            }
            : row {
                : column {
                    : text {
                        label = "Type";
                        mnemonic = "T";
                    }
                    spacer_1;
                }
                : radio_column {
                    key = "cmr_typekey";
                    : radio_button {
                        fixed_width = true;
                        label = "Rectangular";
                        mnemonic = "R";
                        key = "cmr_type_rectangular";
                        allow_accept = true;
                    }
                    : radio_button {
                        fixed_width = true;
                        label = "Polar";
                        mnemonic = "P";
                        key = "cmr_type_polar";
                        allow_accept = true;
                    }
                }
            }
            : row {
                : edit_box {
                    label="Width";
                    key = "cme_wid";
                    mnemonic = "W";
                    edit_width = 4;
                    edit_limit = 4;
                    allow_accept = true;
                }
                : edit_box {
                    label="Depth";
                    key = "cme_dep";
                    mnemonic = "D";
                    edit_width = 4;
                    edit_limit = 4;
                    allow_accept = true;
                }
            }
            : edit_box {
                label="Main bar type";
                key = "cme_main";
                mnemonic = "M";
                edit_width = 4;
                edit_limit = 4;
                allow_accept = true;
            }
            : row {
                : text { label = "Steel Bar"; }
                : edit_box { key = "cme_cst1"; edit_width = 2; edit_limit = 2; }
                : edit_box { key = "cme_cst2"; edit_width = 2; edit_limit = 2; }
                : edit_box { key = "cme_cst3"; edit_width = 2; edit_limit = 2; }
                : edit_box { key = "cme_cst4"; edit_width = 2; edit_limit = 2; }
            }
        }
        : column {
            : boxed_column {
                label = "Hoop bar type";
                : edit_box {
                    label="Bar type";
                    key = "cme_hoop";
                    mnemonic = "H";
                    edit_width = 4;
                    edit_limit = 4;
                    allow_accept = true;
                }
                : row {
                    : edit_box {
                        label="Horizontal";
                        key = "cme_hoph";
                        edit_width = 4;
                        edit_limit = 4;
                        allow_accept = true;
						width=10;
                    }
                    : edit_box {
                        label="Vertical";
                        key = "cme_hopv";
                        edit_width = 4;
                        edit_limit = 4;
                        allow_accept = true;
						width=15;
                    }
                }
            }
            : boxed_column {
                label = "H Steel type";
                : row {
                    : edit_box {
                        label="H Width";
                        key = "cme_hwid";
                        mnemonic = "W";
                        edit_width = 4;
                        edit_limit = 4;
                        allow_accept = true;
						width=15;
                    }
                    : edit_box {
                        label=" H Wb";
                        key = "cme_hwb";
                        mnemonic = "B";
                        edit_width = 4;
                        edit_limit = 4;
                        allow_accept = true;
						width=15;
                    }
                }
                : row {
                    : edit_box {
                        label="H Depth";
                        key = "cme_hdep";
                        mnemonic = "D";
                        edit_width = 4;
                        edit_limit = 4;
                        allow_accept = true;
						width=15;
                    }
                    : edit_box {
                        label=" H Pl";
                        key = "cme_hpl";
                        mnemonic = "L";
                        edit_width = 4;
                        edit_limit = 4;
                        allow_accept = true;
						width=15;
                    }
                }
            }
            : boxed_column {
                label = "Supplement type";
                : row {
                    : image_button {
                        key = "cmim_subs0";
                        fixed_width = true;
                        height       = 2;
                        aspect_ratio = 1;
                        color        = 0;
                    }
                    : image_button {
                        key = "cmim_subs1";
                        fixed_width = true;
                        height       = 2;
                        aspect_ratio = 1;
                        color        = 0;
                    }
                    : image_button {
                        key = "cmim_subs2";
                        fixed_width = true;
                        height       = 2;
                        aspect_ratio = 1;
                        color        = 0;
                    }
                    ///: image_button {
                    ///    key = "cmim_subs3";
                    ///    fixed_width = true;
                    ///    height       = 2;
                    ///    aspect_ratio = 1;
                    ///    color        = 0;
                    ///}
                    : column {
                        : radio_row {
                            key = "cmr_shork";
                            : radio_button { label = "H0"; key = "cmr_shor0"; }
                            : radio_button { label = "H1"; key = "cmr_shor1"; }
                            : radio_button { label = "H2"; key = "cmr_shor2"; }
                        }
                        : radio_row {
                            key = "cmr_sverk";
                            : radio_button { label = "V0"; key = "cmr_sver0"; }
                            : radio_button { label = "V1"; key = "cmr_sver1"; }
                            : radio_button { label = "V2"; key = "cmr_sver2"; }
                        }
                    }
                }
            }
            //: edit_box { label="Tb"; key = "cme_tb"; edit_width = 3; edit_limit = 3; allow_accept = true; }
        }
    }
    spacer_1;
}

clmn_newmod : dialog {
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
                key = "cmm_save";
            }
            : button {
                label = /*MSG366*/"Discard Changes";
                is_cancel = true;
                mnemonic = /*MSG367*/"D";
                key = "cmm_discard";
            }
            : button {
                label = /*MSG368*/"Cancel Command";
                is_cancel = true;
                mnemonic = /*MSG369*/"C";
                key = "cmm_cancel";
            }
        }
    }
}

