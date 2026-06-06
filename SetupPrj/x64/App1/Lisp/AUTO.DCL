dcl_settings : default_dcl_settings { audit_level = 0; }
autoscale :dialog{
    label="AUTO SCALE";
    : boxed_column {
        : toggle {
            label = "Finish Line Remove";
            key = "finish";
        }
        : toggle {
            label = "Door Line Remove";
            key = "door";
        }
        : toggle {
            label = "Stair Non-Slip Remove";
            key = "nslip";
        }
        : toggle {
            label = "Elevator Line Remove";
            key = "elev";
        }
        : toggle {
            label = "Hatch Remove";
            key = "hatc";
        }
        : toggle {
            label = "Dimmension Size Change";
            key = "dimmension";
        }
        : toggle {
            label = "Text Size Change";
            key = "text";
        }
        : row {
            : text_part {
                label = "CURRENT SCALE:";
            }
            : text_part {
                key = "oldscale";
            }
        }
        : edit_box {
            label = "NEW SCALE:";
            key = "newscale";
            edit_width = 6;
            edit_limit = 6;
        }
        : toggle {
            label = "SELECT ALL";
            key = "all";
        }
    }
    spacer;
    ok_cancel;
    spacer;
}
