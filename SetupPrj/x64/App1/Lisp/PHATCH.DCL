phatch : dialog {
    label = "HATCH DRAW";
    : column {
        : row {
            fixed_width  = true;
            : boxed_column {
                fixed_width  = true;
                label = "Hatch Pattern";
                : image {
                    fixed_width  = true;
                    key          = "h_image";
                    color        = 0;
                    height       = 9.0;
                    aspect_ratio = 1.3333;
                }
                : row {
                    : text {
                        label = "Hatch Name :";
                        width = 8;
                    }
                    : text {
                        label = "BYLAYER";
                        key   = "hatch_text";
                        width = 8;
                    }
                }
            }
            : column {
                : boxed_column {
                    label = "Hatch Layer";
                    : row {
                        : button {
                            label    = "Layer  Name";
                            key      = "phat_l_name1";
                            mnemonic = "N";
                        }
                        : edit_box {
                            key        = "phat_l_name2";
                            edit_width = 11;
                        }
                    }
                    : row {
                        fixed_width  = true;
                        : button {
                            label    = "Layer Color";
                            key      = "l_color";
                            mnemonic = "C";
                        }
                        : image_button {
                            key    = "phat_lay_image";
                            color  = 0;
                            width  = 3;
                            aspect_ratio = 0.9;
                        }
                        : text {
                            label = "BYLAYER";
                            key   = "lay_text";
                            width = 8;
                        }
                    }
                } // end boxed_column
                : boxed_column {
                    label = "Hatching Style";
                    : row {
                        : radio_column {
                            fixed_width  = true;
                            : radio_button {
                                key = "phat_n_option";
                                label = "Normal";
                                mnemonic = "N";
                            }
                            : radio_button {
                                key = "phat_o_option";
                                label = "Outer ";
                                mnemonic = "O";
                            }
                            : radio_button {
                                key = "phat_i_option";
                                label = "Ignore";
                                mnemonic = "I";
                            }
                        }
                        //: icon_image {
                        : image_button {
                            key         = "phat_icon_noi";
                            color        = 0;
                            height       = 3.0;
                            aspect_ratio = 1.3333;
                        }
                    }
                    : toggle {
                        label = "Exploded Hatch";
                        key = "phat_exploded";
                        mnemonic = "E";
                    }
                }
            } // end column
        } // end row
        //: boxed_column {
        spacer;
        : column {
            : row {
                fixed_width  = true;
                //: toggle {
                //    label = "AutoScale";
                //    key = "phat_autoscale";
                //    mnemonic = "A";
                //}
                spacer;
                : edit_box {
                    key = "phat_hatscale";
                    label = "Scale" ;
                    edit_width = 4;
                    mnemonic = "S";
                }
                spacer;
                : edit_box {
                    key = "phat_hatangle";
                    label = "Angle";
                    edit_width = 4;
                    mnemonic = "g";
                }
                spacer;
                : edit_box {
                    key = "phat_hatspacing1";
                    label = "Spac1" ;
                    edit_width = 4;
                    mnemonic = "p";
                }
                spacer;
                : edit_box {
                    key = "phat_hatspacing2";
                    label = "Spac2";
                    edit_width = 4;
                    mnemonic = "p";
                }
            }

            : row {
                fixed_width  = true;
                : image_button {
                    key         = "phat_bounddraw";
                    color        = 0;
                    height       = 5.32;
                    aspect_ratio = 1.3333;
                }
                : image_button {
                    key         = "phat_rectdraw";
                    color        = 0;
                    height       = 5.32;
                    aspect_ratio = 1.3333;
                }
                : image_button {
                    key         = "phat_pointdraw";
                    color        = 0;
                    height       = 5.32;
                    aspect_ratio = 1.3333;
                }
                : image_button {
                    key         = "phat_entitysel";
                    color        = 0;
                    height       = 5.32;
                    aspect_ratio = 1.3333;
                }
            }
        } // box column
    }
    spacer_1;
    ok_cancel; //_help;
    errtile;
}
col_layer_dcl : dialog {
    subassembly = 0;
    label = "SELECT LAYER";
    initial_focus = "listbox";
    : concatenation {
        children_fixed_width = true;
        key = "clayer";
        : text_part {
            label = "Current Layer: ";
            width = 15;
        }
        : text_part {
            key = "cur_layer";
            width = 35;
        }
    }
    : row {
        fixed_width = true;
        key = "titles";
        children_fixed_width = true;
        : text {
            label = "Layer Name";
            width = 34;
        }
        : text {
            label = "State";
            width = 9;
        }
        : text {
            label = "Color";
            width = 8;
        }
        : text {
            label = "Linetype";
            width = 12;
        }
    }
    : list_box {
        tabs = "32 35 37 39 41 44 53";
        width = 67;
        height = 12;
        key = "list_lay";
        allow_accept = true;
    }
    : row {
        key = "controls";
        : column {
            key = "lname";
            fixed_width = true;
            : edit_box {
                label = "Set Layer Name:";
                mnemonic = "S";
                key = "edit_lay";
                width = 32;
                edit_width = 32;
                edit_limit = 31;
                allow_accept = true;
            }
        }
    }
    spacer_1;
    ok_cancel;//_help;
    errtile;
}
