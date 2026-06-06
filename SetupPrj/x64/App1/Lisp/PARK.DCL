parkdraw : dialog {
    label = "PARKING DRAW";
    : column {
        : row {
            : boxed_column {
                label = "Parking Pattern";
                : image_button {
                    fixed_width      = true;
                    color            = 0;
                    key              = "h_image";
                    aspect_ratio     = 0.75;
                    width          = 23;
                }
            }
            :column{
                : boxed_column {
                    label = "Draw Option";
                    : row {
                        : button {
                            label    = "Layer  Name";
                            key      = "pkdr_l_name1";
                            mnemonic = "N";
                        }
                        : text {
                            key        = "pkdr_l_name2";
                            width = 10;
                        }
                    }
                    : row {
                        : image_button {
                            key    = "pkdr_lay_image";
                            width  = 3;
                            fixed_width = true;
                            aspect_ratio = 1;
                        }
                        : text {
                            key   = "lay_text";
                            width = 10;
                        }
                        : edit_box {
                           label = "Angle:";
                            key = "pkdr_angle";
                           edit_width = 4;
                           mnemonic = "g";
                        }
                    }
                    : toggle {
                        label = " Auto Numbering ";
                        key = "pkdr_auto_nber";
                        mnemonic = "A";
                    }
                    : row {
                        fixed_width = true;
                        : edit_box {
                            label = "Start:";
                            key = "pkdr_start_nber";
                            edit_width = 4;
                            mnemonic = "S";
							width = 15;
                        }
                        : edit_box {
                            label = "Increse:";
                            key = "pkdr_start_incr" ;
                            edit_width = 4;
                            mnemonic = "I";
							width = 15;
                        }
                    } // end row
                    : row {
                        fixed_width = true;
                        : edit_box {
                            label = "Width:";
                            key = "pkdr_width";
                            edit_width = 4;
                            mnemonic = "W";
							width = 15;
                        }
                        : edit_box {
                            label = "Height:";
                            key = "pkdr_heigth" ;
                            edit_width = 4;
                            mnemonic = "H";
							width = 15;
                        }
                    } // end row
                } // end boxed_column
            } // end column
        } // end row
        : button {
                label      = "Select Parking Type...";
                key        = "pkdr_sel_type";
                mnemonic   = "T";
        }
        : boxed_row {
                label = "Draw Select";
                : text {
                    fixed_width = true;
                    label = "Center";
                    key         = "pkdr_draw_text";
                    edit_width = 6;
                    edit_limit = 6;
                }
                : image_button {
                    fixed_width = true;
                    key         = "pkdr_draw_left";
                    color        = 0;
                    width       = 13;
                    aspect_ratio = 0.75;
                }
                : image_button {
                    fixed_width = true;
                    key         = "pkdr_draw_center";
                    color          = 0;
                    width       = 13;
                    aspect_ratio = 0.75;
                }
                : image_button {
                    fixed_width = true;
                    key         = "pkdr_draw_right";
                    color          = 0;
                    width       = 13;
                    aspect_ratio = 0.75;
                }
        }
    }
	spacer;
    ok_cancel; //_help;
}

parktype : dialog {
    label = "Parking Draw Icon";
    : row
    {
        : boxed_row
        {
            label = "Parking Pattern";
            : column
            {
                : icon_image
                { key = "0"; width = 12; aspect_ratio = 0.75; }
                : icon_image
                { key = "1"; width = 12; aspect_ratio = 0.75; }
                : icon_image
                { key = "2"; width = 12; aspect_ratio = 0.75; }
            }
            : column
            {
                : icon_image
                { key = "3"; width = 12; aspect_ratio = 0.75; }
                : icon_image
                { key = "4"; width = 12; aspect_ratio = 0.75; }
                : icon_image
                { key = "5"; width = 12; aspect_ratio = 0.75; }
            }
            : column
            {
                : icon_image
                { key = "6"; width = 12; aspect_ratio = 0.75; }
                : icon_image
                { key = "7"; width = 12; aspect_ratio = 0.75; }
                : icon_image
                { key = "8"; width = 12; aspect_ratio = 0.75; } // icon_image
            } // column
        } // boxed_row
    } // row
    ok_cancel;
}

