
dcl_settings : default_dcl_settings { audit_level = 0; }
dwg_plots : dialog {
    label = "WARNING";
    : paragraph {
	: text_part {
	    label = "Do you want to PLOTING continue ?";
	}
    }
    spacer_1;
    : row {
	fixed_width = true;
	alignment = centered;
	: default_button {
	    label = "Yes";
	    mnemonic = "Y";
	    key = "yes";
	    width = 8;
	}
	: spacer {
	    width = 2;
	}
	: button {
	    label = "No";
	    mnemonic = "N";
	    key = "no";
	    width = 8;
	}
    }
}
