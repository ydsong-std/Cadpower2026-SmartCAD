dcl_settings : default_dcl_settings { audit_level = 0; }
beam_main : dialog  {
    : row {
        : text {
            key = "bme_file_label1";
            label = "FILE:";
        }
        : text {
            key   = "bme_file_name";
            label = "                                       ";
        }
        : button {
            label = "New ";
            key = "bmb_file_new";
            fixed_width     = true;
            width           = 9;
            mnemonic = "N";
        }
        : button {
            label = "Open";
            key = "bmb_file_open";
            fixed_width     = true;
            width           = 9;
            mnemonic = "O";
        }
    }
    aspect_ratio = 0;
    label = "BEAM LIST DRAW";
    : text {
        label = "Loc-  Girder Name  Qua Wid- Dep- Main Internal  Center  ";
        text = "bme_label";
    }
    : list_box {
        key = "bml_list1";
        width =  45;
        height = 5;
    }
    : row {
        : button {
            label = "Append";
            key = "bmb_append";
            fixed_width     = true;
            width           = 6;
            alignment = centered;
            mnemonic = "A";
        }
        : button {
            label = "Insert";
            key   = "bmb_insert" ;
            fixed_width     = true;
            width           = 6;
            alignment = centered;
            mnemonic = "I";
        }
        : button {
            label = "Delete";
            key   = "bmb_delete";
            fixed_width     = true;
            width           = 8;
            alignment = centered;
            mnemonic = "D";
        }
        : button {
            label = "Save";
            key = "bmb_file_save";
            fixed_width     = true;
            width           = 9;
            mnemonic = "S";
        }
        : button {
            label = "Save As";
            key = "bmb_file_saveas";
            fixed_width     = true;
            width           = 9;
            mnemonic = "S";
        }
        : button {
            label = " Run  ";
            key = "bmb_run";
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
        key   = "bmg_garder";
        : column {
          : boxed_column {
            label = "Garder";
            : row {
                //: toggle {
                //    label="Auto Sheet";
                //    key = "bmt_autopage";
                //}
                : edit_box {
                    label="Locate"; key = "bme_loc";
                    mnemonic = "L"; edit_width=2; edit_limit=2;
                }
            }
            : edit_box {
                label="Garder name";
                key = "bme_name";
                mnemonic = "G"; edit_width=16; edit_limit=16;
            }
            : radio_row {
                : text {
                    label = "Type";
                    key = "bmt_type";
                }
                : radio_button {
                    fixed_width = true;
                    label = "All";
                    mnemonic = "A";
                    key = "bmr_type_all";
                }
                : radio_button {
                    fixed_width = true;
                    label = "Two";
                    mnemonic = "w";
                    key = "bmr_type_two";
                }
                : radio_button {
                    fixed_width = true;
                    label = "Tree";
                    mnemonic = "T";
                    key = "bmr_type_tre";
                }
            }
            : edit_box{
                label="Main bar type";
                key = "bme_main";
                mnemonic = "M"; edit_width = 4; edit_limit = 4;
            }
            : row {
                : edit_box {
                    label="Width";
                    key = "bme_width";
                    mnemonic = "G"; edit_width = 4; edit_limit = 4;
                }
                : edit_box{
                    label=" Depth";
                    key = "bme_depth";
                    mnemonic = "D"; edit_width = 4; edit_limit = 4;
                }
            }
          }
          : boxed_column {
            label = "Steel bar ";
            : row {
                : button { label = "Internal->"; key   = "bme_int"; }
                : edit_box{ key = "bme_int1"; edit_width = 2; edit_limit = 2;
                }
                : edit_box{ key = "bme_int2"; edit_width = 2; edit_limit = 2;
                }
                : edit_box{ key = "bme_int3"; edit_width = 2; edit_limit = 2;
                }
                : edit_box{ key = "bme_int4"; edit_width = 2; edit_limit = 2;
                }
            }
            : row {
                : button { label = "Center  ->"; key   = "bme_cen"; }
                : edit_box{ key = "bme_cen1"; edit_width = 2; edit_limit = 2;
                }
                : edit_box{ key = "bme_cen2"; edit_width = 2; edit_limit = 2;
                }
                : edit_box{ key = "bme_cen3"; edit_width = 2; edit_limit = 2;
                }
                : edit_box{ key = "bme_cen4"; edit_width = 2; edit_limit = 2;
                }
            }
            : row {
                : button { label = "External->"; key   = "bme_ext"; }
                : edit_box{ key = "bme_ext1"; edit_width = 2; edit_limit = 2;
                }
                : edit_box{ key = "bme_ext2"; edit_width = 2; edit_limit = 2;
                }
                : edit_box{ key = "bme_ext3"; edit_width = 2; edit_limit = 2;
                }
                : edit_box{ key = "bme_ext4"; edit_width = 2; edit_limit = 2;
                }
            }
          }
        }
        : column {
          : boxed_column {
            label = "Stirup";
            : edit_box{
                    label = "Stirup Bar type";
                    key = "bme_stirup";
                    mnemonic = "S"; edit_width = 4; edit_limit = 4;
                }
            : row {
                : edit_box {
                    label = "Int";
                    key = "bme_stirup_int";
                    mnemonic = "t"; edit_width = 4; edit_limit = 4;
                }
                : edit_box {
                    label = "Cen";
                    key = "bme_stirup_cen";
                    mnemonic = "i"; edit_width = 4; edit_limit = 4;
                }
                : edit_box {
                    label = "Ext";
                    key = "bme_stirup_ext";
                    mnemonic = "E"; edit_width = 4; edit_limit = 4;
                }
            }
          }
          : boxed_column {
            label = "H Steel";
            : row {
                : edit_box {
                    label="Width";
                    key = "bme_steel_wid";
                    mnemonic = "W"; edit_width = 4; edit_limit = 4;
                }
                : edit_box{
                    label="Depth";
                    key = "bme_steel_dep";
                    mnemonic = "D"; edit_width = 4; edit_limit = 4;
                }
            }
            : row {
                : edit_box{
                    label="H Steel Wb";
                    key = "bme_steel_wb";
                    mnemonic = "B"; edit_width = 2; edit_limit = 2;
                }
                : edit_box{
                    label="H Steel Pl";
                    key = "bme_steel_pl";
                    mnemonic = "L"; edit_width = 2; edit_limit = 2;
                }
            }
          }
          : boxed_column {
            label = "Supplement";
            : edit_box{
                label="Supplement Bar type";
                key = "bme_supplement_bar";
                mnemonic = "U"; edit_width = 4; edit_limit = 4;
            }
            : edit_box{
                label="Quantity";
                key = "bme_quantity";
                mnemonic = "a"; edit_width = 2; edit_limit = 2;
            }
          }
        }
        //: slider {
        //    key = "bmslider";
        //    min_value = 0;
        //    max_value = 100;
        //    width = 1;
        //    height = 15;
        //    layout = vertical;
        //    small_increment = 10;
        //    big_increment = 10;
        //    fixed_width = true;
        //    fixed_height = true;
        //}
    }
}

beam_newmod : dialog {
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
               key = "beam_save";
           }
           : button {
               label = /*MSG366*/"Discard Changes";
               is_cancel = true;
               mnemonic = /*MSG367*/"D";
               key = "beam_discard";
           }
           : button {
               label = /*MSG368*/"Cancel Command";
               is_cancel = true;
               mnemonic = /*MSG369*/"C";
               key = "beam_cancel";
           }
       }
   }
}


beam_run : dialog  {
    label = " BEAM LIST STYLE ";
    //: radio_row {
        : radio_button {
            label = " Fixed size ";
            key = "fix_draw";
            fixed_width     = true;
            //alignment = centered;
            mnemonic = "F";
        }
        : radio_button {
            label = " Optimize size ";
            key = "opt_draw";
            fixed_width     = true;
            //alignment = centered;
            //is_cancel       = true;
            mnemonic = "O";
        }
        : radio_button {
            label = " Auto sheet size ";
            key = "sht_draw";
            fixed_width     = true;
            //alignment = centered;
            //is_cancel       = true;
            mnemonic = "O";
        }
    //}
    spacer_1;
    : row {
     fixed_width = true ;
     alignment = centered ;
        : button {
            label = " Draw ";
            key = "bmbr_draw";
            fixed_width     = true;
            width           = 8;
            is_cancel       = true;
            mnemonic = "D";
        }
        : button {
            label = " Exit ";
            key = "bmbr_exit";
            fixed_width     = true;
            width           = 8;
            is_cancel       = true;
            mnemonic = "x";
        }
    }
}
